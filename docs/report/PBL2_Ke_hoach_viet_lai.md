# Kế hoạch viết lại báo cáo PBL2

## Phạm vi và trình tự

Khảo sát nhánh hiện tại `main`, mốc `d2f7054` (Finalize Sakura learner interface and project handoff). Đối tượng đọc là giảng viên hoặc người lần đầu tiếp cận ứng dụng. Hai đầu ra đặt trong `docs/report/`, cạnh báo cáo cũ. Các phép thử thay đổi dữ liệu dùng thư mục tạm và tài khoản thử.

1. Đọc ghi chú quy định học phần, kiểm tra mẫu Word và ký pháp Chen, lần từ điểm vào đến màn hình, API, tệp TXT và bộ test.
2. Dựng dàn ý theo câu hỏi của người đọc. Viết độc lập, tạo ERD/UML/lưu đồ từ quan hệ và các bước thực hiện trong mã.
3. Build, chạy ứng dụng và bộ kiểm thử. Lấy ảnh qua cơ chế render của raylib và dùng các thao tác trên dữ liệu thử để bổ sung ảnh.
4. Sau khi có bản mới, đối chiếu bản hoàn chỉnh cũ để phát hiện các lỗi còn lặp. Thử đọc với câu hỏi của người ngoài nhóm và sửa theo phát hiện.
5. Cập nhật trường Word, xuất bản xem trước, kiểm lần lượt từng trang và bàn giao hai tệp.

## Dàn ý theo câu hỏi người đọc

| Phần | Câu hỏi | Luận điểm | Bằng chứng | Hình hoặc bảng |
|---|---|---|---|---|
| Bìa, lời mở đầu và danh mục | Công trình của nhóm nào? Tìm phần cần đọc ở đâu? | Giữ nội dung hành chính trên bìa, giới thiệu phạm vi cho người mới. | Mẫu nhóm 1, quy định học phần. | Bìa, mục lục, danh mục hình và bảng. |
| 1. Bài toán và phạm vi | Gặp một từ tiếng Nhật, tôi dùng ứng dụng để làm gì? | Có thể tra từ và tiếp tục ôn trên cùng kho ngoại tuyến. | Từ 学校 trong `vocabulary.txt`, cách chạy trong `README.md` và `main.cpp`. | Bảng quy mô kho. |
| 2. Công việc của hai vai trò | Ai sửa kho? Tôi tìm, lưu và làm bài như thế nào? | Kho dùng chung do quản trị viên cập nhật. Hoạt động của người học gắn với tài khoản. | `Sections.h`, `AdminActions.cpp`, `StudyActions.cpp`, các manager. | Bảng tác vụ và kết quả. |
| 3. Mô hình dữ liệu | Một câu hỏi lấy học liệu ở đâu? Xóa mục từ ảnh hưởng gì? | Mỗi học liệu có một cấp và đúng một chi tiết; câu hỏi có thể liên kết học liệu cùng cấp. | `DataStore::validateRelations`, `FileStorage`, `ResourceManager`, `question.txt`. | ERD Chen theo miền và bảng tệp. |
| 4. Thiết kế và thuật toán | Vì sao biết mã và chỉ nhớ một phần từ cần hai cách tìm? Phần nào nhóm tự viết? | API tách giao diện khỏi nghiệp vụ; chỉ mục phục vụ tìm mã; KMP và Merge Sort phục vụ tìm nội dung; danh sách liên kết giữ lịch sử và thẻ. | `Application.cpp`, `ResourceSearch.cpp`, `KmpMatcher.cpp`, `MergeSort.tpp`, `LinkedList.tpp`. | UML lớp, lưu đồ tra cứu, bảng độ phức tạp. |
| 5. Kiểm chứng | Có bằng chứng gì khi dùng, nạp lại hay gặp dữ liệu sai? | Kết hợp kiểm thử tự động, khung hình raylib và đối chiếu dữ liệu; nêu phạm vi phép thử. | CTest và các ca có tên trong ma trận bằng chứng bên dưới. | Bảng kịch bản và kết quả. |
| 6. Giao diện | Tôi tìm nút nào và đi tiếp ra sao? | Đi từ màn hình mở kho, đăng nhập, hành trình người học đến các tác vụ quản trị. | Khung hình bản dựng hiện tại, ánh xạ từ menu và sự kiện màn hình. | Ảnh chụp, chú thích từng màn hình. |
| Kết luận, tài liệu tham khảo | Nhóm đã làm được gì và còn giới hạn gì? | Chốt năng lực của phiên bản, ràng buộc lưu trữ cục bộ và xuất xứ dữ liệu. | Mã nguồn, kết quả kiểm thử, ghi nhận trong `database/NGUON_DU_LIEU.md`. | Danh mục nguồn. |

## Đối chiếu quy định và mẫu

- `../download/Quy định.md` và bản (1) trùng nội dung. Ghi nhận yêu cầu bài toán quản lý, báo cáo theo mẫu, UML và sơ đồ khối, phần thuật toán và cấu trúc dữ liệu tự cài đặt, thư viện đồ họa được phép. Quy định cũng ghi nhóm hai người và demo 5–7 phút. Mô tả ban đầu ghi terminal. Sản phẩm quan sát là ứng dụng cửa sổ Windows dùng raylib.
- Mẫu `[NHÓM 1] - BÁO CÁO PBL2.docx` cho bìa và định dạng. Khổ A4, lề trái 2,6 cm, phải 2,2 cm, dưới 2,2 cm, trên 2,3 cm ở bìa và 2,4 cm ở thân. Bìa có khung, tiêu đề thân dùng Times New Roman, phần sau bìa đánh số từ 1.
- Đối chiếu ký pháp với `../download/PBL2_ERD_Chen_Den_Trang.png`. Các trường và lực lượng lấy từ phiên bản đang chạy. Mô tả bốn phương án như bốn thuộc tính của câu hỏi theo hình thức lưu thực tế, cách đọc Kanji và ví dụ giữ dưới dạng trường văn bản.
- `PBL2_Bao_cao_hoan_chinh.docx` dành cho rà lỗi sau khi có bản mới.


## Ma trận bằng chứng

| Chức năng hoặc quyết định | Nơi kiểm chứng | Kết quả và phạm vi |
|---|---|---|
| Khởi động với thư mục cục bộ | `apps/raylib/main.cpp`, `AppController::initializeApplication`, `StartupScreen`, `startupRecovery` | Điểm vào Windows là `wmain`. `--data-dir` chọn thư mục. Kho hợp lệ dẫn tới Sign in. Thiếu thư mục, sai dữ liệu hoặc kho đang mở ở phiên khác dẫn tới Open a database. Kho rỗng đã tồn tại hiện Create database. Bản chạy `pbl2_app.exe` đã mở kho thử và hiện Sign in. |
| Hiển thị hai vai trò | `Sections.h`, `AppController::navigate`, `Application::Impl::guard`, `workspaceSmoke` | Bảy mục quản trị, tám mục người học. Việc giới hạn quyền áp dụng ở API, sau bước điều hướng của giao diện. |
| Tra cứu và mở chi tiết | `ResourcesScreen`, `ResourceActions.cpp`, `Application::search`, `Application::submitSearch`, `ResourceManager::search` | Đối chiếu với kho đóng gói. Mục 図書館 có cách đọc としょかん và nghĩa “library”. Mục 学校 có cách đọc がっこう và nghĩa “school”. Ảnh người học mở Kanji 日. Chế độ tìm theo mã riêng ở giao diện quản trị. |
| Lượt tìm và yêu thích theo tài khoản | `PersonalManagers.cpp`, `Application::searchAgain`, `searchHistoryReplay`, `learningConfirmations` | Xem trước chỉ đọc. Truy vấn có nội dung được ghi khi gửi. Tìm lại áp dụng bộ lọc còn hợp lệ. Kiểm thử xóa lịch sử xác nhận dữ liệu của tài khoản khác vẫn còn. |
| Ôn tập và trắc nghiệm | `StudyActions.cpp`, `ReviewSession::rate`, `QuizManager::start`, `Application::quizAnswers`, `learningConfirmations` | Thẻ cần ôn lại trở về cuối hàng chờ. Giao diện chọn cấp và tự lấy tối đa 10 câu đang hoạt động. Kiểm tra xác nhận khi bỏ trống, lưu lượt, làm lại câu sai và xem chi tiết lượt trong Statistics. Nhật ký lưu số tổng hợp của lượt nộp. |
| Tạo, sửa, xóa và lỗi tham chiếu | `ResourceActions.cpp`, `AdminActions.cpp`, `ApplicationService::removeResource`, `ResourceManager::canChange`, `LevelManager::remove` | `workspaceSmoke` tạo, sửa, tra lại, hủy xóa và xóa thử cho cả ba loại. Trên kho sao chép, chọn 学校 rồi thử xóa nhận `question uses resource`. Bản ghi vẫn tồn tại. Đối chiếu R004 trong `vocabulary.txt` và Q002 trong `question.txt`. Mở ảnh Edit question để thấy liên kết hiện trong ô Resource ID. |
| Cấp, tài khoản, kana, câu hỏi | `AdminForm.cpp`, `BackendScreen.cpp`, `UserManager.cpp`, `QuestionManager.cpp`, `accountSelectionAndForm`, `workspaceSmoke` | Thử các biểu mẫu, trạng thái và chi tiết. View details của Question bank lấy bốn cột của danh sách (mã, đề, cấp, trạng thái). Các lựa chọn và liên kết nằm trong biểu mẫu Edit question. Thông báo xóa học liệu bị chặn và trang danh sách câu hỏi chưa hiển thị danh sách tham chiếu. |
| Đổi mật khẩu, thử ghi lại, thoát | `ChangePasswordDialog`, `AppController::requestClose`, `changePasswordFlow` | Thử mật khẩu hiện tại sai, xác nhận không khớp, ghi thành công và lỗi ghi. Chặn ghi bằng tệp tạm trong kho thử, quan sát `Close application?` và lựa chọn thử lưu, thoát bỏ thay đổi, quay lại. |
| Nhập và xuất gói | `ApplicationService::importPackage`, `FileStorage::loadPackage`, `packageOverwrite` | Gói gồm năm tệp. Xác nhận thay tệp đích, nhập vào kho trống và tra lại; gói trùng mã học liệu bị từ chối. Thư mục thử dùng cho cả bên gửi lẫn bên nhận. |
| Liên kết và định dạng | `DataStore::validateRelations`, `FileStorage.cpp`, `docs/data_format.md`, ca `storage` | 11 tệp. Một chi tiết cho một học liệu, loại loại trừ và toàn phần. Favorite duy nhất theo cặp. Câu hỏi có 0 hoặc 1 học liệu cùng cấp, lượt nộp có đúng một tài khoản và cấp. Giữ bốn lựa chọn như bốn trường. Cấp lọc trong lịch sử là giá trị truy vấn, được kiểm lại khi tìm lại. Kana độc lập. |
| Thuật toán và lớp | `src/algorithms/{KmpMatcher.cpp,MergeSort.tpp}`, `src/dsa/LinkedList.tpp`, `src/search/ResourceSearch.cpp`, `src/storage/DataStore.h`, `src/application/Application.cpp` | KMP, Merge Sort và danh sách liên kết đôi do nhóm cài đặt. Vector, bảng băm, `std::shuffle` dùng thư viện chuẩn. Phần triển khai Application sở hữu DataStore và các lớp quản lý. Resource là lớp cơ sở của Vocabulary, Grammar và Kanji. |
| Tính nhất quán khi lưu | `FileStorage::loadAll`, `writeRows`, `saveDirty`, ca `storage_recovery` | Nạp và kiểm tra vào trạng thái tạm. Lưu các bảng cần ghi. Nhật ký hỗ trợ phục hồi khi ghi nhiều tệp bị gián đoạn. Khóa thư mục giới hạn một phiên. Ca phát sinh lỗi trong lúc tạo kho được chụp qua điểm móc thử nghiệm `StorageTestPoint::REPLACED`. |
| Xuất xứ và số lượng | Tệp `database/NGUON_DU_LIEU.md`, đếm dòng dữ liệu UTF-8 theo loại và theo bảng | 10.720 mục gồm 7.809 từ vựng, 2.383 Kanji, 528 ngữ pháp. Bảng kana có 270 mục (120 Hiragana và 150 Katakana). Kho có 8.776 câu hỏi và 5 cấp. Số đếm câu hỏi gồm các trạng thái của ngân hàng. |
| Ngoài phạm vi đã triển khai | Dữ liệu và các API của phiên bản | Đồng bộ nhiều thiết bị, tiến độ lâu dài của từng thẻ và lịch sử đáp án từng câu là hướng có thể phát triển. |

### Môi trường và lệnh tái kiểm

- Nhánh `main`, commit `d2f7054433b0656b639ed134d2585373848984f5`. Khi bắt đầu đã có thay đổi cục bộ ở `database/search_history.txt` và các tệp chưa theo dõi của nhóm. Chỉ lấy dữ liệu học liệu chung cho ca ảnh và tạo tệp hoạt động cá nhân trong thư mục tạm.
- Windows, MSYS2 UCRT64, bản dựng CMake Release. Cache dự án bật `BUILD_TESTING`, `PBL2_BUILD_RAYLIB` và `PBL2_BUILD_EXAMPLE`. Đặt thư mục `C:/msys64/ucrt64/bin` trước trong `Path`, sau đó chạy `cmake --build build-raylib --parallel 6`.
- `ctest --test-dir build-raylib --output-on-failure` đạt 10/10 trong 37,26 giây ở lượt kiểm tra. Danh sách ca gồm `backend`, `algorithms`, `storage`, `storage_recovery`, `api`, `search`, `credentials`, `workflow`, `raylib_state`, `raylib_render`. Thời gian này là thời gian chạy bộ kiểm thử, không dùng làm số liệu hiệu năng của sản phẩm.
- Khởi chạy `build-raylib/pbl2_app.exe --data-dir <kho-thử>` cho ảnh cửa sổ thật. `build-raylib/test_raylib_state.exe --ui-review <thư-mục-ảnh> <thư-mục-học-liệu>` chụp các luồng giao diện theo dữ liệu đóng gói. `--draw <thư-mục-ảnh>` kiểm tra và chụp các trạng thái bổ sung trên fixture.
- Những ảnh biểu mẫu và lỗi nghiệp vụ còn thiếu được ghi từ bản chạy bổ sung trong thư mục tạm, dùng lớp điều khiển và mã vẽ của bản dựng hiện tại. Các ca dựng trên `startupRecovery`, `changePasswordFlow`, `workspaceSmoke`, `packageOverwrite`, `learningConfirmations` và dữ liệu sao chép. Chỉ thêm lệnh chụp khung hình và đầu vào thử trong bản chụp tạm. 
- Kiểm thử lưu kho lần đầu dùng lỗi ghi mô phỏng. Ảnh chọn thư mục là hộp Windows thật, cắt thanh điều hướng cá nhân để giữ vùng chọn. Các ảnh lỗi, màn danh sách và trạng thái thành công được chú thích theo đúng bước phát sinh.

### Đối chiếu yêu cầu môn học

- Quy định lưu cùng tài liệu làm việc nêu thuật toán và cấu trúc dữ liệu tự cài đặt. Chương 4 ghi rõ phần tự viết và phần dùng thư viện chuẩn. Nhóm cần đối chiếu với giảng viên nếu cách áp dụng quy định còn cần xác nhận với các container chuẩn và thư viện băm. Mô tả đề tài ban đầu ghi terminal, còn bản trình diễn đã khảo sát là cửa sổ Windows.
- Báo cáo có ERD Chen tổng thể và bốn hình chi tiết, sơ đồ lớp và sơ đồ khối tra cứu. Ảnh màn hình trong chương cuối là bằng chứng cho phần demo. Slide và thời lượng thuyết trình thuộc buổi báo cáo, ngoài hai tệp bàn giao của yêu cầu này.



## Kiểm kê màn hình và ảnh chụp

Chương 6 minh họa **58/58 màn hình và trạng thái chức năng đã kiểm kê**. Danh mục này đếm từng ngữ cảnh sử dụng riêng, gồm 15 mục điều hướng theo vai trò (8 người học, 7 quản trị), các hộp và trạng thái thao tác hoặc kết quả liên quan. Hai bảng kana, hai mặt thẻ, kết quả trắc nghiệm và biểu mẫu theo loại học liệu là các mục riêng. Các biến thể cuộn, lọc, chuyển trang, thông báo lỗi trong cùng một bố cục và đổi trạng thái hiển thị tức thời được mô tả trong mục liên quan. Không còn màn hình chức năng thiếu ảnh trong danh mục.

| Mục | Vai trò | Nội dung | Số ảnh |
|---|---|---|---:|
| 6.1 | Dùng chung và quản trị khi khởi tạo | Chọn kho, tạo kho, đăng nhập, xử lý dữ liệu chờ lưu | 6 |
| 6.2 | Người học | Tổng quan, tra cứu, chi tiết học liệu, hai bảng kana và chi tiết ký tự | 6 |
| 6.3 | Người học | Yêu thích, lịch sử, ôn tập, đổi mật khẩu và trạng thái lưu | 10 |
| 6.4 | Người học | Chọn cấp, trả lời, xác nhận nộp, kết quả, thống kê và chi tiết | 6 |
| 6.5 | Quản trị viên | Tổng quan, tra và sửa kho, biểu mẫu ba loại, xác nhận xóa và phản hồi | 8 |
| 6.6 | Quản trị viên | Cấp độ, tài khoản, bảng kana, chi tiết và các thao tác quản trị | 14 |
| 6.7 | Quản trị viên | Ngân hàng câu hỏi, xem đề, biểu mẫu, nhập/xuất và xác nhận | 8 |
| **Tổng** | | | **58** |

Ảnh có nguồn từ cửa sổ \`pbl2_app.exe\`, khung render \`--ui-review\` với kho đóng gói, khung render \`--draw\` với fixture, hoặc ca bổ sung tái dùng \`AppController::drawScene\`. Tên khung dưới đây nhận diện ảnh trong lúc kiểm chứng. Mỗi hình có đường thao tác và kết quả trong phần dẫn của bản Word.

| Hình | Mục | Màn hình hoặc trạng thái | Khung hình |
|---:|---|---|---|
| 8 | 6.1 | Mở thư mục kho | \`extra/startup.png\` |
| 9 | 6.1 | Hộp chọn thư mục của Windows | \`folder-picker-crop.png\` |
| 10 | 6.1 | Thiết lập quản trị viên đầu tiên | \`extra/bootstrap.png\` |
| 11 | 6.1 | Thử lưu lại khi tạo kho bị gián đoạn | \`extra/startup-pending.png\` |
| 12 | 6.1 | Đăng nhập vào kho đã mở | \`app-live.png\` |
| 13 | 6.1 | Lựa chọn khi đóng ứng dụng còn thay đổi chờ lưu | \`extra/exit-pending.png\` |
| 14 | 6.2 | Trang tổng quan của người học | \`capture/dashboard-1366x768.png\` |
| 15 | 6.2 | Danh sách kết quả khi tra cứu nội dung | \`capture/search-1366x768.png\` |
| 16 | 6.2 | Chi tiết chữ 日 trong kết quả tra cứu | \`capture/search-R003-1366x768.png\` |
| 17 | 6.2 | Bảng Hiragana của người học | \`capture/hiragana-1366x768.png\` |
| 18 | 6.2 | Bảng Katakana của người học | \`capture/katakana-1366x768.png\` |
| 19 | 6.2 | Chi tiết ký tự Katakana ア | \`capture/kana-detail-1366x768.png\` |
| 20 | 6.3 | Danh sách mục đã lưu | \`capture/favorites-1366x768.png\` |
| 21 | 6.3 | Lịch sử tìm kiếm của người học | \`capture/history-1366x768.png\` |
| 22 | 6.3 | Xác nhận xóa lịch sử tìm kiếm | \`extra/history-clear.png\` |
| 23 | 6.3 | Trang bắt đầu ôn từ Yêu thích | \`capture/review-ready-1366x768.png\` |
| 24 | 6.3 | Mặt trước của thẻ ôn tập | \`capture/review-front-1366x768.png\` |
| 25 | 6.3 | Mặt sau và nút tự đánh giá của thẻ | \`capture/review-answer-1366x768.png\` |
| 26 | 6.3 | Màn tổng kết phiên ôn | \`extra/review-complete.png\` |
| 27 | 6.3 | Biểu mẫu đổi mật khẩu của người học | \`frames-layout/learner-password-masked-800.png\` |
| 28 | 6.3 | Đổi mật khẩu đang chờ lưu | \`frames-layout/learner-password-save-pending-800.png\` |
| 29 | 6.3 | Xác nhận mật khẩu mới đã lưu | \`frames-layout/learner-password-saved-800.png\` |
| 30 | 6.4 | Chọn cấp và bắt đầu trắc nghiệm | \`capture/quiz-ready-1366x768.png\` |
| 31 | 6.4 | Trả lời một câu trắc nghiệm | \`capture/quiz-answered-1366x768.png\` |
| 32 | 6.4 | Xác nhận nộp khi còn câu bỏ trống | \`capture/quiz-confirm-1366x768.png\` |
| 33 | 6.4 | Điểm và kết quả từng câu sau khi nộp | \`capture/quiz-result-1366x768.png\` |
| 34 | 6.4 | Thống kê học liệu và các lượt nộp bài | \`capture/statistics-1366x768.png\` |
| 35 | 6.4 | Chi tiết một lượt nộp bài đã lưu | \`capture/statistics-details-1366x768.png\` |
| 36 | 6.5 | Trang tổng quan của quản trị viên | \`capture/admin-dashboard-1366x768.png\` |
| 37 | 6.5 | Kho quản trị và chi tiết mục từ 学校 | \`extra/admin-school.png\` |
| 38 | 6.5 | Biểu mẫu thêm từ vựng | \`extra/add-vocabulary.png\` |
| 39 | 6.5 | Biểu mẫu thêm mẫu ngữ pháp | \`extra/add-grammar.png\` |
| 40 | 6.5 | Biểu mẫu thêm chữ Kanji | \`extra/add-kanji.png\` |
| 41 | 6.5 | Biểu mẫu sửa học liệu đã chọn | \`extra/edit-resource.png\` |
| 42 | 6.5 | Xác nhận xóa một học liệu | \`extra/delete-resource.png\` |
| 43 | 6.5 | Thông báo khi mục từ vẫn được câu hỏi dùng | \`extra/resource-delete-blocked.png\` |
| 44 | 6.6 | Danh mục cấp độ | \`extra/levels.png\` |
| 45 | 6.6 | Biểu mẫu tạo cấp độ | \`extra/add-level.png\` |
| 46 | 6.6 | Biểu mẫu sửa cấp độ | \`extra/edit-level.png\` |
| 47 | 6.6 | Hộp xác nhận xóa cấp độ | \`extra/delete-level.png\` |
| 48 | 6.6 | Danh sách tài khoản và bộ lọc vai trò | \`capture/admin-accounts-1366x768.png\` |
| 49 | 6.6 | Chi tiết tài khoản do quản trị viên xem | \`frames-layout/admin-accounts-details-1260.png\` |
| 50 | 6.6 | Biểu mẫu tạo tài khoản | \`extra/add-account.png\` |
| 51 | 6.6 | Trạng thái tài khoản sau khi khóa | \`extra/lock-account.png\` |
| 52 | 6.6 | Biểu mẫu đặt lại mật khẩu | \`extra/reset-account.png\` |
| 53 | 6.6 | Bảng kana ở chế độ quản trị | \`extra/admin-alphabet.png\` |
| 54 | 6.6 | Chi tiết ký tự kana khi quản trị | \`extra/admin-alphabet-detail.png\` |
| 55 | 6.6 | Biểu mẫu thêm ký tự kana | \`extra/add-alphabet.png\` |
| 56 | 6.6 | Biểu mẫu chỉnh sửa ký tự kana | \`extra/edit-alphabet.png\` |
| 57 | 6.6 | Xác nhận xóa một ký tự kana | \`extra/delete-alphabet.png\` |
| 58 | 6.7 | Danh sách ngân hàng câu hỏi | \`extra/question-linked-row.png\` |
| 59 | 6.7 | Hộp xem đề đầy đủ và thông tin tóm tắt | \`extra/question-linked-details.png\` |
| 60 | 6.7 | Biểu mẫu tạo câu hỏi | \`extra/add-question.png\` |
| 61 | 6.7 | Biểu mẫu sửa câu hỏi và liên kết | \`extra/edit-linked-question.png\` |
| 62 | 6.7 | Hộp xác nhận xóa câu hỏi | \`extra/delete-question.png\` |
| 63 | 6.7 | Trang chọn thư mục nhập hoặc xuất gói học liệu | \`extra/packages.png\` |
| 64 | 6.7 | Kiểm tra danh sách tệp trước khi xuất đè | \`extra/package-export-confirm.png\` |
| 65 | 6.7 | Xác nhận nhập gói vào kho hiện tại | \`extra/package-import-confirm.png\` |


### Trạng thái gần nhau được gộp

- Đăng nhập sai, tài khoản khóa và chờ đăng nhập dùng chung biểu mẫu Sign in. Trang Open a database giữ bố cục khi báo thư mục rỗng, thiếu, bận hoặc lỗi dữ liệu. Trạng thái tạo kho chờ lưu có ảnh riêng vì nút và bước tiếp theo thay đổi.
- Chuyển bộ lọc, chuyển dòng, thay khóa sắp xếp và duyệt cuộn giữ vùng tra cứu. Chế độ tra mã có trên Resources của quản trị viên. Các nhóm âm mở rộng nằm trong tab kana tương ứng.
- Dừng ôn dùng cùng vùng kết thúc phiên với thông báo dừng. Làm lại câu sai quay về màn trả lời Quiz với nhóm câu vừa sai hoặc bỏ trống. Đổi trạng thái câu hỏi và nhận kết quả nhập/xuất cập nhật ngay trên trang đang mở.
- Chi tiết mục, form, hộp xác nhận và kết quả được giữ riêng khi người đọc phải dùng nút khác ở bước kế tiếp. Màn chọn thư mục của Windows được chụp một lần vì cùng dùng một hộp cho mở kho và nhập/xuất.

## Rà soát và bàn giao

- Bản viết mới và dàn ảnh được soạn trước khi mở báo cáo hoàn chỉnh cũ. Đối chiếu sau đó cho thấy cần giữ mã lưu trữ ở đúng chỗ giải thích, tránh dùng một mục từ cho mọi chương và giải nghĩa nút theo ngữ cảnh. Bản mới dùng 図書館 để mở đầu, 日 ở hành trình người học, và 学校 khi giải thích ràng buộc và sửa liên kết.
- Lượt đọc độc lập chỉ nhận bản Word. Người đọc lần đúng các đường đi của hai vai trò, ngôn ngữ hiển thị, quan hệ Câu hỏi–Học liệu, mở lại lượt đã nộp và ôn từ Yêu thích. Rà soát đã tách Thống kê khỏi lịch hoạt động, sửa lời dẫn nút tra mã, thay ảnh điểm và thống kê bằng cùng lượt đã lưu, và bổ sung đúng hàng Q002, màn xem đề, biểu mẫu có ô Resource ID.
- Rà lại toàn văn tiếng Việt, bảng, tiêu đề và chú thích. Tên thao tác tiếng Anh đi cùng nghĩa tiếng Việt ở lần đầu cần tìm trên ảnh. Các đoạn giải thích dùng hành động và đối tượng trước khi dùng mã hoặc tên lớp. Hình và bảng được đánh số liên tục trong bản Word.
- Sơ đồ lớp có chín khai báo được đối chiếu với dòng nguồn ở commit khóa. Archify đạt kiểm tra mô hình, kết xuất và hiển thị trình duyệt cho bản sơ đồ lớp. Dùng SVG cho các sơ đồ in để giữ đúng ký pháp Chen và đường nối, rồi xuất ảnh độ phân giải cao để nhúng Word. Các sơ đồ được kiểm tra cùng bản kết xuất A4.
- Giữ bìa, lề theo từng section, đầu/chân trang và đánh số thân bài từ 1. Tính lại mục lục, danh mục hình, danh mục bảng và tham chiếu bằng Microsoft Word. Rà toàn bộ bản kết xuất 49 trang. Năm bảng dùng chữ và viền đen, nền trắng hoặc xám nhạt. Ảnh ứng dụng giữ tỷ lệ, màu và ngữ cảnh thao tác.
- Ghi nhận một lỗi hiển thị ở cửa sổ quản trị kana 800 × 560. Bảng có thể che một phần biểu mẫu hoặc hộp xác nhận. Chương 5 và hình mở biểu mẫu kana cho thấy hành vi quan sát được. Bộ kiểm thử chức năng thao tác được bằng phím Tab trên fixture.
- Kết quả thuộc nhánh hiện tại. Hai tài liệu tham chiếu và các tệp nguồn của ứng dụng được giữ nguyên. Những thao tác tạo và ghi dữ liệu ở các ảnh đều dùng kho thử.

Hai tệp bàn giao trong \`docs/report/\` là \`PBL2_Ke_hoach_viet_lai.md\` và \`PBL2_Bao_cao_viet_lai.docx\`.
