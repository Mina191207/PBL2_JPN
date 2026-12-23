# Kế hoạch hoàn thiện báo cáo PBL2

## Phạm vi và nguồn đối chiếu

- Đề tài **Xây dựng hệ thống quản lý và tra cứu kho học liệu tiếng Nhật**. Độc giả là giảng viên và sinh viên lần đầu xem sản phẩm.
- Nhánh **main**, commit **d2f7054433b0656b639ed134d2585373848984f5** (*Finalize Sakura learner interface and project handoff*). database/search_history.txt đã có thay đổi trước khi làm báo cáo. Nội dung lịch sử này nằm ngoài ví dụ.
- Nền Word là **[NHÓM 1] - BÁO CÁO PBL2.docx**. Giữ nguyên bìa, logo, khung, thông tin nhóm, hai phần A4, lề, đầu/chân trang và kiểu định dạng của mẫu. SHA-256 mẫu là 66090D433CA9758E629B913E8DA1B09A71D99CEC306D557D8F51F49611D7DEA3.
- Không tìm thấy AGENTS.md trong dự án hoặc thư mục cha trực tiếp. Quy định tại D:/Truong Le/download/Quy định.md yêu cầu UML/sơ đồ khối, mô tả dự án ghi giao diện terminal và có yêu cầu tự cài cấu trúc dữ liệu/thuật toán. Bản bàn giao dùng Raylib, tự cài KMP, Merge Sort và danh sách liên kết đôi, đồng thời dùng container STL và std::shuffle. Nhóm cần xác nhận cách áp dụng quy định cho giao diện và STL.
- Mẫu và docs/backend_design_3.md ghi nhận bản thiết kế trước đây. Mã trên main xác định hành vi hiện thực. Kết quả chạy xác định mức đã quan sát. Ví dụ lấy từ dòng R004 trong kho, gồm 学校, がっこう, school, cấp L005 (JLPT N5).
- Ba điểm cần đồng bộ gồm lời mở đầu giới thiệu bốn chương, “Các phân hệ chính” đổi từ 1.6 thành 1.5 và bỏ “Bảng B.1” khỏi danh mục vì thân mẫu không có bảng tương ứng. Thêm bảng ca kiểm thử ở mục 4.5.

## Bản đồ nội dung

| Mục trong mẫu | Câu hỏi người đọc cần được giải đáp | Ý chính và ví dụ | Tệp/hàm/test làm căn cứ | Hình hoặc bảng cần dùng | Tiêu chí hoàn thành |
| --- | --- | --- | --- | --- | --- |
| Bìa | Đây là báo cáo của nhóm nào? | Giữ nội dung và bố cục. | Tệp mẫu, section 1. | Logo và khung gốc. | So ảnh trang đầu khi kết xuất. |
| Lời mở đầu | Vì sao cần kho và báo cáo đi theo mạch nào? | Viết lại từ tình huống tìm 学校. Giữ lời cảm ơn. | Mẫu, README.md, kho TXT. | — | Nêu desktop C++17/Raylib và đúng bốn chương. |
| Mục lục | Tìm nội dung và số trang ở đâu? | Giữ vị trí, làm mới trường Word từ Heading 1–3. | Styles và trường TOC. | — | Khớp tiêu đề và trang. |
| Danh mục hình | Hình nào giải thích thao tác, quan hệ và thuật toán? | Viết lại theo chú thích thực tế. | Chú thích và trường tham chiếu trang. | Các hình trong bản cuối. | Khớp tên, số và trang. |
| Danh mục bảng | Bảng nào mô tả chức năng, dữ liệu và kết quả? | Tạo lại từ chú thích, bỏ B.1. | Chú thích và trường tham chiếu trang. | Các bảng trong bản cuối. | Khớp tên, số và trang. |
| 1.1 Bối cảnh | Học liệu là gì? | Viết lại từ 学校, cách đọc, nghĩa, ví dụ và cấp. | database/vocabulary.txt, learning_resource.txt, resource_levels.txt. | — | Phân biệt học liệu với hoạt động học. |
| 1.2 Mục tiêu | Phần mềm giải quyết việc nào? | Tra cứu, quản trị, ôn lại mục đã lưu. | README.md, CMakeLists.txt, include/pbl2/Application.h. | — | Mục tiêu kiểm được bằng thao tác. |
| 1.3 Đối tượng và phạm vi | Ai làm gì? Kho chạy ở đâu? | Người học, Admin, thư mục cục bộ. | apps/raylib/Sections.h, src/application/Application.cpp (Impl::guard). | Bảng 1.1 | Nêu rõ quyền và phạm vi offline. |
| 1.4–1.5 Hướng tiếp cận, phân hệ | Các phần trao đổi dữ liệu gì? | Raylib gọi API C++, dữ liệu riêng gắn UserId. | apps/raylib/main.cpp, app/AppController.cpp, src/application/Application.cpp, src/storage/DataStore.h. | — | Mục 1.5 liền sau 1.4. |
| 2.1–2.2 Quyền và tài khoản | Tài khoản vào kho thế nào? | Mở/khởi tạo kho, đăng nhập, khóa/mở, đặt lại và đổi mật khẩu. | StartupScreen.cpp, LoginScreen.cpp, src/application/managers/UserManager.cpp, tests/test_credentials.cpp. | Bảng 2.1 | Tách điều hướng giao diện và kiểm quyền API. |
| 2.3 Quản lý kho | Khi nào Admin xóa được học liệu? | R004 có Q002 tham chiếu. Ca xóa được dọn Favorite và dựng lại chỉ mục. | apps/raylib/app/ResourceActions.cpp:50, Application.cpp:541, ApplicationService.cpp:32, database/question.txt:2, tests/test_api.cpp. | — | Nêu cả chấp nhận, từ chối và hậu quả. |
| 2.4 Tra cứu | Từ khóa, bộ lọc và nút gửi làm gì? | Tìm 学校, lọc Vocabulary/N5, xem R004. Xem trước, gửi, đường exact ID. | ResourcesScreen.cpp, ResourceActions.cpp:50, Application.cpp:250, src/search/ResourceSearch.cpp:53, tests/test_raylib_state.cpp:298. | Bảng 2.2, ảnh Raylib nếu đạt. | Khớp UI và quy tắc điểm. |
| 2.5 Yêu thích và lịch sử | Chương trình lưu gì sau lượt học? | Lưu cặp người học–học liệu. Lịch sử giữ tùy chọn tìm. | PersonalManagers.cpp, Application.cpp:276, StudyActions.cpp, tests/test_search.cpp:89. | — | Nêu hành vi với truy vấn rỗng và kết quả rỗng. |
| 2.6 Kana, câu hỏi, thống kê | Các chức năng quanh kho hoạt động thế nào? | Kana độc lập. Câu hỏi theo JLPT, có thể gắn học liệu cùng cấp. Thống kê đếm theo loại. | AlphabetManager.cpp, QuestionManager.cpp, ResourceManager.cpp:107, tests/test_api.cpp. | Bảng 2.3 | Nêu vai trò và điều kiện. |
| 2.7 Ôn thẻ | R004 đến hàng đợi thẻ thế nào? | Mở Review, lật thẻ, Nhớ/Chưa nhớ. | ApplicationService.cpp:84, src/domain/ReviewSession.cpp, StudyActions.cpp, examples/backend_example.cpp. | — | Nêu nguồn, điều kiện đánh giá và kết quả. |
| 2.8 Quiz | Tạo, chấm và làm lại quiz ra sao? | Giới hạn API và UI, câu bỏ trống, điểm lưu, thử lại câu sai. | QuizManager.cpp, QuizSession.cpp, StudyActions.cpp, tests/test_api.cpp. | Bảng 2.3 | Phân biệt kết quả lưu với trạng thái phiên. |
| 2.9 Nhập/xuất | Gói gồm gì, khi nào bị từ chối? | Năm tệp. Kiểm cấp, ID, và xác nhận tệp sẽ bị thay. | ApplicationService.cpp:136, AdminActions.cpp, FileStorage.cpp, tests/test_api.cpp:483. | Bảng 2.3, 4.2 | Nêu phạm vi gói và phản hồi lỗi. |
| 3.1 Dữ liệu | Nối các dòng TXT của R004 với yêu thích và câu hỏi thế nào? | Theo ID qua metadata, vector từ vựng, cấp độ và Favorite. | docs/data_format.md, src/storage/FileStorage.cpp, DataStore.cpp, R004/L005/Q002. | Hình 3.1 | Đúng khóa và bội số liên kết logic. |
| 3.2–3.4 Vector, chỉ mục và container phụ | Khi nào quét, khi nào tìm theo ID? | Vector theo giá trị, chỉ mục loại/vị trí, tập kiểm quan hệ và mảng bốn đáp án. | DataStore.h/.cpp, Question.h, ResourceSearch.cpp. | Bảng 3.1, 3.2 | Nêu giới hạn khi vị trí dịch chuyển. |
| 3.5 Danh sách đôi | Vì sao dùng cho lịch sử và hàng đợi thẻ? | Chèn/lấy hai đầu, duyệt ngược, cấp ID bằng quét. | src/dsa/LinkedList.h/.tpp, PersonalManagers.cpp, ReviewSession.cpp, tests/test_algorithms.cpp:26. | Bảng 3.3 | Tách thao tác nút khỏi việc ghi TXT. |
| 3.6 Độ phức tạp | Một phép dò khác nghiệp vụ ra sao? | Định nghĩa N, B, m, K, H, F, Q và tách quét/sort/I/O. | ResourceSearch.cpp, KmpMatcher.cpp, MergeSort.tpp, FileStorage.cpp. | Bảng 3.4 | Ước lượng có giả thiết. |
| 4.1 Triển khai | Sự kiện Raylib đi qua các lớp nào? | ResourcesScreen, AppController, Application, manager, kho và lưu trữ. | main.cpp, AppController.cpp, ResourceActions.cpp, Application.cpp:51. | Hình 4.1 hoặc sơ đồ khối ở 4.3 | Giải thích đường trả về UI. |
| 4.2 OOP | Ai sở hữu gì? Đa hình ở đâu? | PImpl, DataStore theo giá trị, Resource::makeReviewCard, Favorite lưu ID. So với lưu bản sao. | Application.h/.cpp, resource.h, vocabulary.cpp, grammar.cpp, kanji.cpp, ApplicationService.cpp:84. | UML lớp và Bảng 4.1 | Phân biệt đa hình lúc tạo thẻ và chấm điểm tìm kiếm. |
| 4.3 Thuật toán | KMP, Merge Sort và shuffle làm gì? | Chuẩn hóa và tiền xử lý mẫu một lần, chấm điểm rồi sắp, xáo chỉ số câu hợp lệ. | KmpMatcher.cpp, MergeSort.tpp, SearchText.cpp, ResourceSearch.cpp, QuizManager.cpp. | Sơ đồ khối tra cứu. | Nêu phần tự cài và phần thư viện. |
| 4.4 Lưu trữ | Nạp/ghi lỗi dẫn đến trạng thái gì? | Kiểm UTF-8/schema/tham chiếu, ghi bảng dirty, khóa kho, lưu lại và phục hồi. | FileStorage.cpp, Paths.cpp, ApplicationService.cpp:114, tests/test_storage*.cpp. | Bảng 4.2, hình lưu trữ nếu phù hợp. | Nêu giới hạn khi thay nhiều tệp. |
| 4.5 Kết quả | Ca nào chạy với đầu vào và kỳ vọng gì? | Build Windows, ca thường/biên/sai, UI và dữ liệu mẫu. | CMakeLists.txt, tests/, examples/backend_example.cpp và log. | Bảng 4.3 | Mỗi kết quả có phạm vi quan sát. |
| Kết luận và hướng phát triển | Bàn giao gì, còn giới hạn nào? | Nêu phần đã chạy, giới hạn tìm kiếm và dữ liệu quiz. | Chương 1–4 và log chạy. | — | Mỗi hướng phát triển gắn với một giới hạn. |
| Tài liệu tham khảo | Có thể kiểm lại từ đâu? | Dẫn nguồn trực tiếp về cơ chế, build và nguồn học liệu. | Commit, tài liệu kỹ thuật, quy định môn học. | — | Mỗi nguồn thực sự được dùng. |

## Trình tự thực hiện

1. Chốt commit, đọc mẫu và quy định, truy vết mã đến TXT.
2. Dựng bằng cấu hình README trên thư mục tạm, chạy CTest với fixture. Kiểm riêng ví dụ R004 trên bản sao học liệu.
3. Viết theo mạch người học trước, cơ chế sau. Dùng clarity để rà căn cứ và tính liền mạch. Dùng humanizer-vi để giữ giọng báo cáo của nhóm và bảo toàn điều kiện.
4. So hình mẫu với mã, dùng archify cho sơ đồ cần thay, kiểm nhánh và quan hệ ở kích thước in.
5. Chèn nội dung vào bản sao Word, cập nhật trường, kết xuất và so bìa. Đọc thử từ tài liệu cuối, ghi câu trả lời và điểm còn phải xác nhận.


## Đối chiếu thiết kế và hiện thực

| Dấu vết trong mẫu hoặc tài liệu trước | Căn cứ trên nhánh main | Cách thể hiện trong bản Word |
| --- | --- | --- |
| Tệp quy định mô tả dự án chạy trên terminal. Bản mẫu tập trung vào backend và coi Raylib là target riêng. | CMakeLists.txt tạo pbl2_app với PBL2_BUILD_RAYLIB. apps/raylib/main.cpp mở cửa sổ và chạy AppController. Bản dựng và bài raylib_render đã chạy trên Windows. | Nêu desktop Raylib ngay ở lời mở đầu. Mô tả dòng sự kiện từ Search library đến Application rồi trở lại giao diện. |
| Bản vẽ tay PBL2.pdf trong thư mục download phác kho, phân vai và các tệp theo cấp. | Kho hiện dùng danh mục learning_resource.txt, ba tệp theo loại cùng metadata cấp, tổng cộng 11 tệp cho kho đầy đủ. | Theo R004 qua hai dòng TXT, L005 và đối tượng Vocabulary trước khi giải thích quan hệ riêng. |
| Bảng 4.1 cũ nêu Resource::matchScore và makeReviewCard cùng là lời gọi đa hình. | include/pbl2/domain/resource.h khai báo makeReviewCard. src/search/ResourceSearch.cpp chấm qua ContentQuery và khóa xây sẵn của mỗi đối tượng. | Đưa đa hình vào ví dụ tạo thẻ. Phân tích KMP và xếp hạng ở mục thuật toán. |
| Mẫu mô tả API tra theo mã và thống kê theo cấp. | ResourcesScreen.cpp chỉ hiện chế độ ID cho Admin. Các vị trí gọi statistics() từ AppController.cpp và StudyActions.cpp dùng đếm toàn kho. API có tham số LevelId tùy chọn. | Tách thao tác theo vai trò khỏi lựa chọn API. Ví dụ dành cho người học dùng tìm nội dung. |
| Mục 4.5 của mẫu chỉ báo có test source và chưa xác nhận build. | Bản dựng Release mới, CTest, ca API R004 và khung hình Raylib có kết quả ở dưới. | Dùng bảng đối chiếu đầu vào, kỳ vọng, quan sát, kèm giới hạn phép thử. |

## Kết quả kiểm chứng và cách làm lại

### Dựng và chạy kiểm thử

- Dựng ngày 30/11/2026 trên Windows, bằng CMake, GCC 15.2.0, MinGW Makefiles và MSYS2 UCRT64. Dùng thư mục build tạm và bản sao các TXT của kho. Bật `PBL2_BUILD_RAYLIB`, `PBL2_BUILD_EXAMPLE` và `BUILD_TESTING`. Không dùng build-raylib có sẵn để báo kết quả.
- Lệnh cùng cấu hình, tại thư mục gốc dự án sau khi lấy các phụ thuộc như README. `<build-tạm>` là thư mục dựng mới và `<kho-sao>` là thư mục chứa bản sao các TXT.
  
  ```powershell
  cmake -S . -B "<build-tạm>" -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release "-DCMAKE_PREFIX_PATH=C:/msys64/ucrt64" -DPBL2_BUILD_RAYLIB=ON -DPBL2_BUILD_EXAMPLE=ON -DBUILD_TESTING=ON "-DPBL2_DATA_DIR=<kho-sao>"
  cmake --build "<build-tạm>" --parallel 6
  ctest --test-dir "<build-tạm>" --output-on-failure
  ```

- Kết quả CTest ghi 10/10 đạt, 0 thất bại. Các tên là backend, algorithms, storage, storage_recovery, api, search, credentials, workflow, raylib_state và raylib_render. 46,65 giây là tổng thời gian chạy bộ test trên máy dùng để kiểm tra, không dùng làm số đo hiệu năng tra cứu. Bài raylib_render gọi `test_raylib_state --draw`; bài raylib_state chạy các ca điều khiển và trạng thái.
- Đối chiếu ca dữ liệu lỗi với `tests/test_storage.cpp::malformedTests`. Tạo fixture hợp lệ và nạp trước, rồi thay nội dung favorites.txt bằng `F001|U002|R999`. Kỳ vọng nạp lỗi và giữ trạng thái cũ. Assertion kiểm lỗi, số người/câu hỏi và học liệu đã nạp đều đạt.
- Đối chiếu xem trước, gửi truy vấn và mở lại với `tests/test_raylib_state.cpp::searchHistoryReplay`. Đối chiếu danh sách đôi và thuật toán với `tests/test_algorithms.cpp`. Đối chiếu từ chối xóa rồi xóa thành công với fixture của `tests/test_api.cpp`. Quy trình ghi lỗi, thử lại và phục hồi sau gián đoạn thuộc `tests/test_storage_recovery.cpp`.

### Ca bổ sung R004 trên dữ liệu của dự án

Một chương trình API dùng riêng trong thư mục tạm liên kết cùng thư viện vừa dựng. Tạo kho trống cùng Admin và Learner thử, đóng kho, chép bảy tệp nội dung chung từ bản sao, rồi nạp lại. Không dùng tài khoản hoặc lịch sử mẫu làm chứng cứ.

1. Với Learner, gọi `startReview()` khi danh sách rỗng và nhận từ chối. Gọi `submitSearch()` với 学校 có khoảng trắng toàn chiều rộng hai đầu, loại VOCABULARY và L005. R004 có điểm 4, cách đọc がっこう và đúng một lượt lịch sử. Gửi truy vấn chỉ chứa khoảng trắng vẫn trả các mục phù hợp theo bộ lọc mà không tạo thêm dòng.
2. Gọi `addFavorite(R004)` rồi mở phiên ôn. Mặt trước là 学校, đánh giá trước khi lật bị từ chối, mặt sau sau khi lật có がっこう. Đánh giá chưa nhớ giữ lại thẻ duy nhất, rồi lật lại và đánh giá đã nhớ để kết thúc. Đóng và nạp lại vẫn có một yêu thích và một lượt lịch sử.
3. Learner bị từ chối khi yêu cầu xóa. Với Admin, `removeResource(R004)` bị từ chối với “question uses resource” và R004 vẫn tồn tại. Thử lại sau khi xóa câu hỏi Q002 qua API. Lệnh lưu thành công, R004 và Favorite liên quan biến mất, lịch sử vẫn còn.

Ảnh Hình 2.1 là khung hình của mã giao diện trên main. Bộ dựng thử Raylib được dùng với trình điều khiển đầu vào trong thư mục tạm, chọn truy vấn 学校 và xác nhận mục mở có mã R004. Ảnh 1366 × 768 được cắt viền và thanh điều hướng để các vùng tìm và chi tiết đọc rõ hơn khi in. Đây là một lượt kết xuất thực với đầu vào mô phỏng. Chưa kiểm riêng việc gõ kana/kanji qua bộ gõ của hệ điều hành trên máy demo.

### Hình và biên tập

- Hình 3.1, 4.1 và 4.4 lấy từ mẫu sau khi đối chiếu các quan hệ, luồng gọi và quy trình ghi. Chú thích và lời dẫn đã sửa theo nội dung mới. UML học liệu và sơ đồ khối tìm nội dung dùng Archify. Cả hai qua kiểm tra schema, nguồn theo commit, kiểm chứng đầu ra và trình duyệt. Bản in dùng ảnh tĩnh mật độ cao xuất từ sơ đồ.
- UML tập trung vào lớp cơ sở và ba lớp con. Bảng 4.1 bổ sung vai trò, bội số, quyền sở hữu trong Application và DataStore, cùng quan hệ xuyên qua ID. Mô hình TXT là mô hình logic, trong đó các bảng liên kết qua mã.
- Đã rà với clarity và humanizer-vi theo từng chương, giữ thuật ngữ, điều kiện xử lý và kết quả thử. Lượt đọc độc lập chỉ mở báo cáo Word. Người đọc trả lời được toàn bộ các câu về luồng tra–lưu–ôn, dữ liệu chung/riêng, đánh đổi khi lưu ID, bằng chứng chạy và hai nhánh xóa. Hai điểm họ yêu cầu rõ hơn đã được sửa: Search library là tên màn người học còn ResourcesScreen là lớp xử lý, và ca thử đã xóa bản ghi câu hỏi Q002 trước khi thử xóa lại học liệu.

## Nhóm xác nhận trước khi nộp

1. Đối chiếu với giảng viên về Raylib so với mô tả terminal ban đầu và về phạm vi sử dụng STL, trong đó có `std::shuffle`. Báo cáo ghi rõ những phần nhóm tự cài và những phần dùng thư viện.
2. Chạy thử demo trên máy sẽ thuyết trình, đặc biệt nhập tiếng Nhật bằng bộ gõ, mở kho dự định dùng và thực hiện lượt tìm–lưu–ôn. Giữ riêng thông tin đăng nhập thử và kho demo khỏi kho làm việc.


## Nghiệm thu Word

- Kết xuất bản sao bằng Microsoft Word 16.0. Báo cáo có 24 trang PDF xem trước, gồm bìa, phần đầu, bốn chương, kết luận và tài liệu tham khảo. Số trang in bắt đầu từ Lời mở đầu.
- Bìa bản kết xuất trùng từng pixel với bìa từ tệp mẫu khi so ở cùng độ phân giải. Hai phần A4 và đầu/chân trang giữ theo mẫu. Kiểm lại SHA-256 của tệp mẫu và tệp lịch sử trước khi bàn giao.
- Cập nhật mục lục Word cùng trường số hình, số bảng, tham chiếu chéo và số trang của danh mục. Kiểm đủ 6 hình nội dung, 11 bảng và 17 điểm tham chiếu. Các tiêu đề được ráp lại sau khi phân trang, mục 1.5 đã có, Bảng B.1 đã được bỏ.
- Rà trực quan cả 24 trang ở bản kết xuất, kiểm chữ Nhật, lề bảng, tiêu đề, hình và chú thích. Chỉnh lại căn giữa hình, ngắt dòng tiêu đề Chương 4, vị trí bảng điểm và đoạn giới hạn. Bảng 4.2 tiếp tục ở trang sau với hàng tiêu đề lặp. Gói Open XML qua kiểm tra schema.
