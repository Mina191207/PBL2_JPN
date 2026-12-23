from collections import defaultdict
from datetime import datetime, timezone
import json
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path.cwd()
DATA = ROOT / ".ua"
WORK = DATA / "intermediate"
TMP = DATA / "tmp"
LESSONS = ROOT / "outputs/pbl2-understand"
SKILL = Path(sys.argv[1]).resolve()


def read(path):
    return json.loads(path.read_text(encoding="utf-8"))


def save(path, data):
    path.write_text(json.dumps(data, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")


def invoke(script, *args, json_output=False):
    result = subprocess.run(["node", str(SKILL / script), *map(str,args)], check=True,
                            stdout=subprocess.PIPE if json_output else None, text=True, encoding="utf-8")
    return json.loads(result.stdout) if json_output else None


graph = read(LESSONS / "do-thi.json")
scan = read(WORK / "scan-result.json")
batches = {batch["batchIndex"]:batch for batch in read(WORK / "batches.json")["batches"]}
schedule = read(WORK / "analysis-schedule.json")
evidence_hashes = read(TMP / "study-structure.json")["sourceHashes"]
assert graph["project"]["gitCommitHash"] == subprocess.check_output(["git","rev-parse","HEAD"],text=True).strip()
inventory = {file["path"]:file for file in scan["files"]}
base_nodes = {node["filePath"]:node for node in graph["nodes"] if "lineRange" not in node}
assert set(base_nodes) == set(inventory)
assert not scan.get("importFailures")

context = {
    "CMakeLists.txt":"Định nghĩa thư viện tĩnh pbl2_backend, frontend pbl2_app và các target kiểm thử, migration, benchmark, ví dụ.",
    "database/alphabet.txt":"Các bản ghi kana với hệ chữ, ký tự, romaji, nhóm, thứ tự và ghi chú.",
    "database/grammar.txt":"Chi tiết mẫu ngữ pháp, nghĩa, cấu trúc, cách dùng, ví dụ và ghi chú.",
    "database/kanji.txt":"Chi tiết Hán tự, nghĩa, số nét, cách đọc và ví dụ.",
    "database/learning_resource.txt":"Bảng ghép ID học liệu với loại học liệu và cấp độ.",
    "database/quiz_attempt.txt":"Bảng lưu lần nộp quiz theo người dùng, cấp, số câu, điểm và thời gian UTC.",
    "database/resource_levels.txt":"Bảng cấp độ, nhóm cấp, tên, thứ tự và mô tả.",
    "database/vocabulary.txt":"Chi tiết từ vựng, cách đọc, nghĩa, từ loại và ví dụ.",
    "docs/backend_api.md":"Hợp đồng API C++ công khai cho client desktop và ví dụ.",
    "docs/backend_architecture.md":"Kiến trúc backend, ranh giới giữa giao diện API, nghiệp vụ và lưu trữ.",
    "docs/backend_audit.md":"Tài liệu rà soát kỹ thuật backend trong repo.",
    "docs/backend_completion.md":"Ghi nhận phạm vi hoàn thành và các điểm kiểm chứng của backend.",
    "docs/backend_design_3.md":"Thiết kế backend phiên bản 3, các mô hình và ràng buộc.",
    "docs/backend_learning_guide.md":"Tài liệu trong repo hướng dẫn đọc source backend.",
    "docs/backend_review.md":"Ghi nhận quá trình review backend.",
    "docs/data_format.md":"Hợp đồng 11 bảng TXT, các cột, định dạng và quan hệ tham chiếu.",
    "docs/search_benchmark.md":"Cách chạy benchmark tìm kiếm với dữ liệu tổng hợp và hiểu các phép đo.",
    "database/NGUON_DU_LIEU.md":"Ghi nhận nguồn dữ liệu học tiếng Nhật đi kèm dự án.",
}
canonical = {"code":"file","config":"config","docs":"document","data":"table","infra":"resource",
             "script":"file","markup":"file"}
symbol_type = {"function":"function","lambda":"function","class":"class","enum":"class","alias":"class"}
relabel = {}
nodes_by_file = defaultdict(list)
for node in graph["nodes"]:
    path = node["filePath"]
    source_kind = inventory[path]["fileCategory"]
    old = node["id"]
    count = node.get("lines")
    if "lineRange" in node:
        node_type = symbol_type[node["type"]]
        label = node["qualified"]
        count = node["lineRange"][1] - node["lineRange"][0] + 1
        new_id = node_type + ":" + old.split(":",1)[1]
    else:
        node_type = canonical[source_kind]
        label = node["name"]
        new_id = f"{node_type}:{path}"
    relabel[old] = new_id
    item = {
        "id":new_id, "type":node_type, "name":label, "filePath":path,
        "summary": context.get(path,node["summary"]) if "lineRange" not in node else node["summary"],
        "tags": [],
        "complexity": "complex" if count > 200 else "moderate" if count >= 50 else "simple",
    }
    if "lineRange" in node:
        item["lineRange"] = node["lineRange"]
        if node.get("signature"):
            item["languageNotes"] = node["signature"]
    nodes_by_file[path].append(item)

assert len(set(relabel.values())) == len(relabel)
file_by_id = {node["id"]:node["filePath"] for node in graph["nodes"]}
edges_by_file = defaultdict(list)
for edge in graph["edges"]:
    src,tgt = edge["source"],edge["target"]
    kind = "related" if edge["type"] == "defines" else edge["type"]
    entry = {"source":relabel[src],"target":relabel[tgt],"type":kind,
             "direction":"forward","weight":edge["weight"]}
    if kind == "calls":
        entry["description"] = f"Điểm gọi {edge['expression']} tại dòng {edge['line']}."
    elif edge["type"] == "defines":
        entry["description"] = "Cài đặt tương ứng với khai báo."
    edges_by_file[file_by_id[src]].append(entry)

for scheduled in schedule["batches"]:
    index = scheduled["batchIndex"]
    batch = batches[index]
    structure_path = WORK / scheduled["structurePath"]
    structure = read(structure_path)
    expected = {entry["path"] for entry in batch["files"]}
    available = {entry["path"] for entry in structure["results"]} | set(structure.get("filesSkipped",[]))
    assert not structure.get("failures") and not structure.get("filesUnreadable")
    assert expected == available
    for path in expected:
        if path in evidence_hashes:
            assert evidence_hashes[path] == structure["sourceHashes"][path],f"Mã nguồn đã đổi: {path}"
        else:
            # Confirm the text is readable in this revision and retain the targeted metadata.
            (ROOT / path).read_text(encoding="utf-8-sig")
    print(f"Lô {index}/{len(batches)} · " + ", ".join(sorted(expected)[:3]),flush=True)
    semantic_path = WORK / f"semantic-{index}.json"
    save(semantic_path, {
        "nodes":[node for path in sorted(expected) for node in nodes_by_file[path]],
        "edges":[edge for path in sorted(expected) for edge in edges_by_file[path]],
    })
    result = invoke("materialize-batch.mjs",ROOT,structure_path,semantic_path,
                    WORK / f"batch-{index}.json",json_output=True)
    assert not result["failures"]
    invoke("complete-batch.mjs",ROOT,index,result["partCount"])

invoke("validate-full-analysis.mjs",ROOT)
subprocess.run([sys.executable,str(SKILL / "merge-batch-graphs.py"),str(ROOT)],check=True)
assembled = read(WORK / "assembled-graph.json")
merged_ids = {node["id"] for node in assembled["nodes"]}
assert set(relabel.values()) <= merged_ids

layers = [{**layer,"nodeIds":[relabel[node_id] for node_id in layer["nodeIds"]]} for layer in graph["layers"]]
tour = [{**step,"nodeIds":[relabel[node_id] for node_id in step["nodeIds"]]} for step in graph["tour"]]
save(WORK / "layers.json",layers)
save(WORK / "tour.json",tour)
invoke("normalize-tour.mjs",ROOT)
tour = read(WORK / "tour.normalized.json")
now = datetime.now(timezone.utc).isoformat()
assembled.update(version="1.0.0",kind="codebase",project={**graph["project"],"analyzedAt":now},layers=layers,tour=tour)
save(WORK / "assembled-graph.json",assembled)

step_by_node = {}
for step in tour:
    for node_id in step["nodeIds"]:
        step_by_node.setdefault(node_id,step["order"])
notes_by_path = {}
for filename in ["giao-dien.md","backend.md","mien-du-lieu.md","kiem-thu.md"]:
    text = (LESSONS / filename).read_text(encoding="utf-8")
    headings = list(re.finditer(r"^#{2,6}\s+`([^\n`]+\.(?:h|hpp|cpp|tpp))`\s*$",text,re.M))
    for ix,heading in enumerate(headings):
        end = headings[ix+1].start() if ix+1<len(headings) else len(text)
        overview = re.sub(r"\[[^\]]+\]\([^)]+\)","",text[heading.end():end]).strip()
        notes_by_path[heading[1]] = overview
assert set(notes_by_path) == set(evidence_hashes)

lessons = {}
fallbacks = {"Phần cài đặt tại dòng nguồn.","Khai báo chữ ký trong file này.",
             "Kiểu C++ được định nghĩa trong file này.","Callable cục bộ trong phạm vi của đoạn xử lý đang hiển thị."}
for path,nodes in nodes_by_file.items():
    whole,*symbols = nodes
    intro = notes_by_path.get(path,whole["summary"])
    sections = []
    candidates = sorted(symbols,key=lambda node:(
        node["summary"] in fallbacks,node["summary"].startswith("Trả trực tiếp biểu thức"),
        -(node["lineRange"][1]-node["lineRange"][0]),node["lineRange"][0]))
    seen_ranges = set()
    for node in candidates:
        if len(sections) == 10:
            break
        span = tuple(node["lineRange"])
        if span in seen_ranges or node["summary"] in fallbacks:
            continue
        seen_ranges.add(span)
        section = {"title":node["name"],"explanation":node["summary"],"lineRange":node["lineRange"]}
        if whole["id"] in step_by_node:
            section["tourOrder"] = step_by_node[whole["id"]]
        sections.append(section)
    sections.sort(key=lambda section:section["lineRange"])
    lessons[path] = {"overview":intro,"sections":sections}
save(WORK / "code-lessons.normalized.json",{"version":1,"generatedAt":now,"files":lessons})

invoke("validate-review.mjs",ROOT,"full")
invoke("finalize-full.mjs",ROOT)
(WORK / "code-lessons.normalized.json").replace(DATA / "code-lessons.json")
print(f"Đã xuất bản {len(assembled['nodes'])} nút, {len(assembled['edges'])} cạnh, {len(layers)} tầng và {len(tour)} mục hướng dẫn.",flush=True)
