from collections import Counter, defaultdict
from pathlib import Path
from urllib.parse import quote
import json
import re
import subprocess


ROOT = Path.cwd()
SCRATCH = ROOT / ".ua/tmp"
OUT = ROOT / "outputs/pbl2-understand"
SCAN = json.loads((ROOT / ".ua/intermediate/scan-result.json").read_text(encoding="utf-8"))
AST = json.loads((SCRATCH / "study-ast.json").read_text(encoding="utf-8"))
MARKDOWN = ["giao-dien.md", "backend.md", "mien-du-lieu.md", "kiem-thu.md"]
LAYER_INFO = [
    ("ui", "Giao diện raylib", "Vòng lặp, màn hình, input và điều phối sự kiện."),
    ("api", "Hợp đồng C++", "Façade công khai, DTO, enum và các giới hạn đầu vào."),
    ("app", "Nghiệp vụ ứng dụng", "Façade, các manager và service điều phối thao tác."),
    ("domain", "Mô hình miền", "Thực thể có kiểu, xác thực dữ liệu và các phiên học."),
    ("search", "Tìm kiếm và cấu trúc dữ liệu", "Chuẩn hóa, dò chuỗi, sắp xếp và danh sách liên kết."),
    ("storage", "Kho dữ liệu và lưu trữ", "Chỉ mục, TXT, khóa và phục hồi ghi."),
    ("tests", "Kiểm thử và ví dụ", "Các executable kiểm thử, benchmark và client mẫu."),
    ("project", "Build, dữ liệu mẫu và tài liệu", "CMake, hướng dẫn và học liệu cục bộ trong phạm vi quét."),
]


def layer_for(path):
    prefixes = [
        (("apps/",), "ui"), (("include/pbl2/domain/", "src/domain/"), "domain"),
        (("include/",), "api"), (("src/application/",), "app"),
        (("src/algorithms/", "src/search/", "src/dsa/"), "search"),
        (("src/storage/",), "storage"), (("tests/", "examples/"), "tests"),
    ]
    return next((key for group, key in prefixes if path.startswith(group)), "project")


def parse_notes():
    by_path = {}
    for filename in MARKDOWN:
        path = OUT / filename
        if not path.exists():
            continue
        data = path.read_text(encoding="utf-8")
        headings = list(re.finditer(r"^#{2,6}\s+`([^\n`]+\.(?:h|hpp|cpp|tpp))`\s*$", data, re.M))
        used = Counter()
        for i, heading in enumerate(headings):
            path = heading[1]
            end = headings[i + 1].start() if i + 1 < len(headings) else len(data)
            body = data[heading.end():end].strip()
            body = re.sub(r"\[[^\]]+\]\([^)]+\)", "", body)
            slug = path.replace("/", "").replace(".", "")
            used[slug] += 1
            if path in by_path:
                raise ValueError("Tiêu đề trùng trong tài liệu: " + path)
            by_path[path] = (body, filename, slug)
    return by_path


def soften(text):
    return text.replace("`", "").replace("**", "").strip(" ·|")


def file_summary(path, notes):
    basename = Path(path).stem
    if path in notes:
        body = notes[path][0]
        lines = [soften(line.lstrip("- ")) for line in body.splitlines()
                 if line.strip() and not line.startswith(("#", "|"))]
        if lines:
            return lines[0]
    if path.startswith("database/"):
        return "Bảng học liệu hoặc tài liệu nguồn dữ liệu đi kèm ứng dụng."
    if path.startswith("docs/"):
        return f"Tài liệu sẵn có của dự án về {basename.replace('_', ' ')}."
    return {
        ".clang-format": "Quy tắc định dạng mã C++.",
        ".clangd": "Cấu hình phân tích mã của clangd.",
        "CMakeLists.txt": "Định nghĩa thư viện backend, frontend raylib cùng các target ví dụ, migration, benchmark và test.",
        "README.md": "Giới thiệu ứng dụng, chức năng, cách build và cấu trúc repo.",
        "DESIGN.md": "Hướng dẫn thiết kế giao diện desktop.",
        "PRODUCT.md": "Mô tả người dùng, chức năng và mục tiêu của sản phẩm.",
    }.get(path, "File hỗ trợ của dự án.")


def semantic_summary(symbol, notes, path):
    if symbol["type"] == "function":
        if symbol.get("special"):
            return "Khai báo C++ đánh dấu thao tác theo quy tắc của lớp (" + symbol["special"].rstrip(";") + ")."
        match = re.fullmatch(r"\{ return ([^;]+); \}", symbol.get("body", ""))
        if match:
            return "Trả trực tiếp biểu thức " + match[1] + "."
    if path in notes:
        name = symbol["name"]
        fields = [line.strip() for line in notes[path][0].splitlines() if line.strip()]
        matches = [line for line in fields if re.search(r"`[^`\n]*?(?<![\w:])" + re.escape(name) + r"(?!\w)[^`\n]*`", line)]
        if matches:
            line = min(matches, key=len).lstrip("- ")
            if line.startswith("|"):
                line = " · ".join(cell.strip() for cell in line.strip("|").split("|") if cell.strip())
            return soften(line)
    if symbol["type"] in {"class", "enum", "alias"}:
        return {
            "class": "Kiểu C++ được định nghĩa trong file này.",
            "enum": "Tập giá trị có tên của kiểu liệt kê.",
            "alias": "Bí danh cho kiểu C++ đã khai báo.",
        }[symbol["type"]]
    if symbol["type"] == "lambda":
        return "Callable cục bộ trong phạm vi của đoạn xử lý đang hiển thị."
    return "Phần cài đặt tại dòng nguồn." if symbol["kind"] == "definition" else "Khai báo chữ ký trong file này."


def owner_without_templates(text):
    return re.sub(r"<[^<>]*>", "", text)


def resolve_one(candidates, argc=None):
    if not candidates:
        return None
    if argc is not None:
        candidates = [node for node in candidates if node.get("minArgs", 0) <= argc <= node.get("maxArgs", 0)]
    if len(candidates) == 1:
        return candidates[0]
    return None


def make_graph(notes):
    file_nodes = {}
    symbol_nodes = {}
    edges = {}
    by_name = defaultdict(list)
    types = defaultdict(list)
    definitions = defaultdict(list)
    by_file = defaultdict(list)
    for file in SCAN["files"]:
        path = file["path"]
        kind = "file" if path in AST else ("config" if path in {"CMakeLists.txt", ".clang-format", ".clangd"} else "document")
        node_id = f"{kind}:{path}"
        file_nodes[path] = {"id": node_id, "name": Path(path).name, "type": kind, "filePath": path,
                            "lines": AST.get(path, {}).get("lines", file["sizeLines"]), "summary": file_summary(path, notes),
                            "layer": layer_for(path), "tags": []}
        if path in notes:
            file_nodes[path]["lesson"] = notes[path][1] + "#" + notes[path][2]
    for path, info in AST.items():
        for symbol in info["symbols"]:
            name = symbol["qualified"]
            line = symbol["range"][0]
            col = symbol.get("column", 0)
            node_id = f'{symbol["type"]}:{path}:{name}@{line}:{col}'
            if node_id in symbol_nodes:
                raise ValueError(node_id)
            record = {"id":node_id, "filePath":path, "layer":layer_for(path), "tags":[],
                      **symbol, "lineRange":symbol["range"], "summary":semantic_summary(symbol, notes, path)}
            symbol_nodes[node_id] = record
            by_file[path].append(record)
            if symbol["type"] == "class":
                types[owner_without_templates(name)].append(record)
            if symbol["type"] == "function" and symbol["kind"] == "definition" and not symbol.get("special"):
                definitions[owner_without_templates(name)].append(record)
                by_name[symbol["name"]].append(record)

    def edge(source, target, relation, **evidence):
        if source == target and relation not in {"calls"}:
            return
        id_key = (source, target, relation, evidence.get("line"))
        edges[id_key] = {"source": source, "target": target, "type": relation,
                         "direction": "forward", "weight": {"contains":1,"imports":0.7,"calls":0.8,
                         "inherits":0.9,"defines":0.8}.get(relation,0.6), **evidence}

    imports = {path:set(items) for path,items in SCAN["importMap"].items()}
    for path, target in [("src/algorithms/MergeSort.h","src/algorithms/MergeSort.tpp"),
                         ("src/dsa/LinkedList.h","src/dsa/LinkedList.tpp")]:
        imports[path].add(target)
    for path, sources in imports.items():
        for target in sorted(sources):
            edge(file_nodes[path]["id"], file_nodes[target]["id"], "imports")

    member_owners = {
        "application_":"Application", "app":"AppController",
        "impl_":"Application::Impl", "impl_->data":"DataStore", "impl_->users":"UserManager",
        "impl_->levels":"LevelManager", "impl_->resources":"ResourceManager", "impl_->favorites":"FavoriteManager",
        "impl_->histories":"HistoryManager", "impl_->alphabet":"AlphabetManager", "impl_->quizzes":"QuizManager",
        "impl_->questions":"QuestionManager", "impl_->storage":"FileStorage", "impl_->service":"ApplicationService",
        "users_":"UserManager", "data_":"DataStore", "storage_":"FileStorage", "quizzes_":"QuizManager",
        "favorites_":"FavoriteManager", "review_":"ReviewSession", "session_":"QuizSession",
        "mainScreen_":"MainScreen", "loginScreen_":"LoginScreen", "backendScreen_":"BackendScreen",
        "resourcesScreen_":"ResourcesScreen", "startupScreen_":"StartupScreen", "changePasswordDialog_":"ChangePasswordDialog",
        "matcher":"KmpMatcher", "pending_":"DoublyLinkedList",
    }
    scoped_receivers = {
        ("src/application/Application.cpp", "resources"):"ResourceManager",
        ("src/application/Application.cpp", "histories"):"HistoryManager",
        ("src/application/Application.cpp", "service"):"ApplicationService",
        ("src/search/ResourceSearch.cpp", "query"):"ContentQuery",
        ("src/storage/FileStorage.cpp", "temp"):"StagedFile",
        ("src/storage/FileStorage.cpp", "copy"):"StagedFile",
    }
    for node in symbol_nodes.values():
        path = node["filePath"]
        owner = owner_without_templates(node.get("owner",""))
        owner_node = resolve_one([record for record in types[owner] if record["filePath"] == path])
        if node["type"] == "lambda":
            enclosing = [
                record for record in by_file[path] if record["type"] == "function"
                and record["lineRange"][0] <= node["lineRange"][0] <= node["lineRange"][1] <= record["lineRange"][1]
                and record["kind"] == "definition"
            ]
            if enclosing:
                owner_node = min(enclosing,key=lambda record:record["lineRange"][1]-record["lineRange"][0])
        edge(owner_node["id"] if owner_node else file_nodes[path]["id"], node["id"], "contains")
        for base in node.get("bases",[]):
            parent = resolve_one(types[owner_without_templates(base)])
            if parent:
                edge(node["id"], parent["id"], "inherits")
        if node["type"] == "function" and node["kind"] == "declaration":
            name = owner_without_templates(node["qualified"])
            same_name = [candidate for candidate in definitions[name]
                         if path in imports.get(candidate["filePath"],set()) or candidate["filePath"] in imports.get(path,set())]
            candidate = resolve_one(same_name,node["maxArgs"])
            if candidate:
                edge(node["id"], candidate["id"],"defines")
        if node["type"] != "function" or node["kind"] != "definition":
            continue
        for call in node.get("calls", []):
            target = None
            callee = owner_without_templates(call["name"])
            bare = callee.split("::")[-1]
            expression = call["expression"]
            argc = call["argc"]
            receiver = re.match(r"^(.*?)(?:->|\.)(?:[\w]+)(?:<[^>]*>)?$", expression)
            if not callee:
                continue
            if receiver:
                receiver_text = re.sub(r"\s+", "", receiver[1])
                if receiver_text == "this":
                    target = resolve_one(definitions[f"{owner}::{bare}"], argc)
                elif path.startswith(("apps/","src/")):
                    receiver_class = scoped_receivers.get((path, receiver_text)) or member_owners.get(receiver_text)
                    if receiver_class:
                        target = resolve_one(definitions[receiver_class + "::" + bare], argc)
            elif "::" in callee:
                target = resolve_one(definitions[callee], argc)
            else:
                if owner:
                    target = resolve_one(definitions[f"{owner}::{bare}"], argc)
                if not target:
                    local = [candidate for candidate in by_name[bare] if candidate["filePath"] == path and not candidate["owner"]]
                    target = resolve_one(local, argc)
                if not target and len(by_name[bare]) == 1:
                    candidate = by_name[bare][0]
                    headers = imports.get(path, set())
                    target_headers = imports.get(candidate["filePath"], set())
                    header_declares = any(
                        c["kind"] == "declaration" and not c["owner"] and c["name"] == bare
                        for header in headers for c in by_file[header])
                    template_visible = any(candidate["filePath"] in imports.get(header,set()) for header in headers)
                    if not candidate["owner"] and (candidate["filePath"] in headers or
                        (headers & target_headers or template_visible) and header_declares):
                        target = candidate
            if target:
                call["target"] = target["id"]
                edge(node["id"], target["id"], "calls", line=call["line"], expression=expression)

    sections = [
        ("Khởi động và đăng nhập", ["apps/raylib/main.cpp","apps/raylib/app/AppController.cpp","src/application/Application.cpp"], "Từ entry point đến lần vẽ đầu và cập nhật phiên."),
        ("Tìm kiếm và lịch sử", ["apps/raylib/app/ResourceActions.cpp","src/search/ResourceSearch.cpp","src/application/managers/PersonalManagers.cpp"], "So sánh đường tìm theo ID với KMP và theo dõi lần ghi lịch sử."),
        ("Ôn thẻ và quiz", ["apps/raylib/app/StudyActions.cpp","src/domain/ReviewSession.cpp","src/application/managers/QuizManager.cpp"], "Đi theo hai cách lưu trạng thái học."),
        ("Ghi dữ liệu và phục hồi", ["src/application/ApplicationService.cpp","src/storage/DataStore.cpp","src/storage/FileStorage.cpp"], "Theo dõi dirty bit, staging, khóa và commit."),
        ("Đối chiếu với kiểm thử", ["tests/test_algorithms.cpp","tests/test_storage_recovery.cpp","examples/backend_example.cpp"], "Tìm use case tương ứng trong test và client API."),
    ]
    graph = {
        "version": "1.0.0",
        "project":{"name":"PBL2_JPN","languages":["C++17"],"frameworks":["raylib"],
                   "description":"Ứng dụng desktop học tiếng Nhật dùng kho TXT cục bộ.",
                   "gitCommitHash":subprocess.check_output(["git","rev-parse","HEAD"], text=True).strip()},
        "notes":{
            "method":"Đồ thị tra cứu độc lập. Khai báo và điểm gọi lấy từ cây cú pháp C++, không thực hiện liên kết kiểu toàn chương trình.",
            "callResolution":"Chỉ nối các ứng viên một nghĩa theo phạm vi được nhận diện và kiểu receiver đã đối chiếu. Các lời gọi khác vẫn có biểu thức và dòng nguồn.",
            "scope":"Khảo sát hai nhánh điểm vào trên Windows và nền tảng khác. Điều kiện tiền xử lý và điều phối ảo có thể làm đường chạy thực tế khác nhau.",
            "diagnostics":{path:entry["diagnostics"] for path,entry in AST.items() if entry["diagnostics"]},
        },
        "nodes":[*file_nodes.values(), *symbol_nodes.values()],
        "edges":list(edges.values()),
        "layers":[{"id":"layer:"+key,"name":name,"description":description,
                   "nodeIds":[node["id"] for node in file_nodes.values() if node["layer"] == key]}
                  for key,name,description in LAYER_INFO],
        "tour":[{"order":i,"title":name,"description":description,"nodeIds":[file_nodes[path]["id"] for path in paths]}
                for i,(name,paths,description) in enumerate(sections,1)]
    }
    # The source-link URL and the IDE-style line reference are also shown in the explorer.
    for node in graph["nodes"]:
        node["sourceUrl"] = "../../" + quote(node["filePath"], safe="/")
    return graph


def write_catalog(graph, notes):
    details = defaultdict(list)
    files = {}
    edges = defaultdict(list)
    for edge in graph["edges"]:
        if edge["type"] == "imports":
            edges[edge["source"]].append(edge["target"].split(":", 1)[-1])
    for node in graph["nodes"]:
        if "lineRange" in node:
            details[node["filePath"]].append(node)
        else:
            files[node["filePath"]] = node
    sections = [
        "# Danh mục 123 file C++", "",
        "Đối chiếu theo danh sách file C++ do Git theo dõi. Mỗi mục có đường dẫn, số dòng, include nội bộ và các khai báo/định nghĩa lấy từ cây cú pháp. Các overload có số dòng riêng. Xem tài liệu theo tầng để đọc diễn giải nghiệp vụ.", "",
        "| Nhóm | File |",
        "| --- | ---: |",
    ]
    counts = Counter(files[path]["layer"] for path in AST)
    for key,name,_desc in LAYER_INFO:
        if counts[key]:
            sections.append(f"| {name} | {counts[key]} |")
    for path in AST:
        file = files[path]
        sections += ["", f"## `{path}`", "", f"{file['summary']} ({file['lines']} dòng.) [Mã nguồn](../../{quote(path, safe='/')})", ""]
        if path in notes:
            sections += [f"[Diễn giải theo file]({notes[path][1]}#{notes[path][2]})", ""]
        if edges[file["id"]]:
            sections += ["Include nội bộ gồm " + ", ".join("`"+target+"`" for target in edges[file["id"]]) + ".", ""]
        if not details[path]:
            sections += ["Cây cú pháp không có khai báo hàm hay kiểu có tên trong file này."]
            continue
        sections += ["| Dòng | Ký hiệu | Dạng |", "| ---: | --- | --- |"]
        for node in sorted(details[path],key=lambda n:n["lineRange"][0]):
            label = {"definition":"cài đặt","declaration":"khai báo","class":"lớp","struct":"struct","enum":"enum",
                     "alias":"bí danh","lambda":"lambda","union":"union"}.get(node["kind"],node["kind"])
            sig = node["qualified"].replace("|",r"\|")
            line = node["lineRange"][0]
            sections.append(f"| [{line}](../../{quote(path,safe='/')}#L{line}) | `{sig}` | {label} |")
    (OUT / "danh-muc.md").write_text("\n".join(sections) + "\n", encoding="utf-8")


notes = parse_notes()
graph = make_graph(notes)
all_ids = {node["id"] for node in graph["nodes"]}
assert len(all_ids) == len(graph["nodes"])
assert all(edge["source"] in all_ids and edge["target"] in all_ids for edge in graph["edges"])
for node in graph["nodes"]:
    if "lineRange" in node:
        start, end = node["lineRange"]
        assert 1 <= start <= end <= AST[node["filePath"]]["lines"], node
print(json.dumps({"filesCpp":len(AST),"notes":len(notes),"unexplained":sorted(set(AST)-set(notes)),
                  "nodeTypes":Counter(node["type"] for node in graph["nodes"]),
                  "edgeTypes":Counter(edge["type"] for edge in graph["edges"])},ensure_ascii=True))
blob = json.dumps(graph, ensure_ascii=False, separators=(",",":"))
(OUT / "do-thi.json").write_text(blob + "\n", encoding="utf-8")
template = (SCRATCH / "study-explorer.html").read_text(encoding="utf-8")
(OUT / "tra-cuu.html").write_text(template.replace("<!-- GRAPH_DATA -->",blob.replace("<",r"\u003c")), encoding="utf-8")
write_catalog(graph, notes)
