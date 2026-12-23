# Ôn theo lịch FSRS-6 trong PBL2_JPN

**Đề tài** — Xây dựng hệ thống quản lý và tra cứu kho học liệu tiếng Nhật

Người học lưu một học liệu vào Favorites để đưa nó vào lịch. Khi mở Review, Scheduled ưu tiên nội dung đã đến hạn. Free practice cho phép học lại bất cứ lúc nào và giữ nguyên lịch. Quiz vẫn có phiên và lịch sử riêng.

## Kịch bản bảo vệ 90 giây

Từ thư mục gốc, chạy sau khi build với BUILD_TESTING=ON. Chọn tên thư mục chưa tồn tại. Trình tạo từ chối ghi lên thư mục cũ.

```powershell
.\build-raylib\test_fsrs.exe --demo .\build-raylib\demo-R479
.\build-raylib\pbl2_app.exe --data-dir .\build-raylib\demo-R479
```

| Giây | Thao tác | Điểm trình bày |
|---|---|---|
| 0–15 | Đăng nhập learner1 với mật khẩu demo123. Mở Review từ Dashboard. | Một thẻ Due. R479 là 図書館, đã ôn 9 ngày trước, D=5, S=8, đến hạn hôm qua. |
| 15–30 | Start review, tự nhớ nghĩa, bấm Space. | Chỉ sau khi lật mới hiện としょかん, library và ví dụ. Đọc bốn khoảng đang hiển thị. |
| 30–45 | Chọn 3 Good, xem số lượt lưu và giờ địa phương. | Khoảng nhiều ngày do mô hình tính. Lịch được ghi trước khi kết thúc lượt. |
| 45–65 | Sign out, đăng nhập learner2 cùng mật khẩu. Mở Review và lật chính thẻ đó. | Due 0, New 1. Bốn khoảng lần đầu là 1 phút, 5 phút 30 giây, 10 phút, 8 ngày. Chọn Again. |
| 65–80 | Chỉ giờ hẹn sau 1 phút, chuyển Free practice, lật và chọn Known. | Có thể luyện ngay mà không đổi lịch hay phải chờ. |
| 80–90 | Mở review_state.txt của bản demo ở chế độ chỉ đọc. | Chỉ một học liệu nhưng U002 và U003 có hai dòng riêng. Không chỉnh đồng hồ máy. |

Hai tài khoản và ví dụ đều thuộc fixture. Muốn diễn lại, tạo thư mục demo khác. Giờ tuyệt đối thay đổi theo lúc tạo và lúc chấm.

## Luồng gọi và trách nhiệm

1. MainScreen hiển thị số Due trên nút Review. StudyScreen nhận click, Space, phím 1–4 hoặc Tab và Enter. Khi lật có chuyển động, đợi đủ 420 ms. Khi giảm chuyển động, hiện ngay mặt sau. ↑/↓ hoặc con lăn cuộn nội dung.
2. StudyActions gọi Application. Backend lấy user từ phiên hiện hành, kiểm tra Learner và epoch. ApplicationService duyệt Favorites, tra chỉ mục (UserId, ResourceId), sắp hạn tăng dần rồi số ID tăng dần, nối thẻ mới theo thứ tự Favorites.
3. Resource::makeReviewCard() gọi đa hình Vocabulary, Kanji hoặc Grammar. ReviewCard giữ nội dung. ReviewSession quản lý current, revealed, hàng đợi DoublyLinkedList và trạng thái chờ ghi. Free practice dùng rateReview(bool), sai thì nối cuối. Scheduled không đưa Again trở lại lượt hiện tại.
4. Khi lật, FsrsScheduler chạy bốn lần trên cùng trạng thái và mốc UTC. UI đọc khoảng giây. Khi chấm, backend tính tại thời điểm bấm. Nếu khoảng được chọn đã thay đổi thì trả lỗi, cập nhật cả bốn lựa chọn và yêu cầu chọn lại. Nếu đồng hồ lùi so với preview thì từ chối.
5. ApplicationService cập nhật đúng một khóa và đánh dấu REVIEWS. FileStorage ghi staging rồi thay file. Khi thành công mới tăng ratingCount và chuyển thẻ. PENDING giữ nguyên thẻ, khóa chấm và cho Retry save. Đọc thêm [hợp đồng API](backend_api.md) và [TXT](data_format.md).

## Đặc tả và công thức

Tham chiếu [py-fsrs v6.3.0, scheduler.py](https://github.com/open-spaced-repetition/py-fsrs/blob/v6.3.0/fsrs/scheduler.py), [MIT, Open Spaced Repetition](py-fsrs-LICENSE.txt). Bản C++ chạy offline, không huấn luyện trọng số, không fuzz. Mảng w đánh số từ 0.

```text
w = [0.212, 1.2931, 2.3065, 8.2956, 6.4133, 0.8334, 3.0194,
     0.001, 1.8722, 0.1666, 0.796, 1.4835, 0.0614, 0.2629,
     1.6483, 0.6014, 1.8729, 0.5425, 0.0912, 0.0658, 0.1542]
```

g = 1, 2, 3, 4 tương ứng Again, Hard, Good, Easy. D là độ khó, S là độ ổn định tính bằng ngày. R là xác suất nhớ theo mô hình. Mỗi lượt dùng D và S cũ để cập nhật S rồi mới đổi D.

```text
d = -w20
F = 0.9^(1/d) - 1
t = floor((now - last) / 86400)
R = (1 + F*t/S)^d
A(g) = w4 - exp(w5*(g-1)) + 1
D0 = clamp(A(g), 1, 10)              S0 = w[g-1]
D' = clamp(w7*A(4) + (1-w7)*(D - w6*(g-3)*(10-D)/9), 1, 10)

t = 0    k = exp(w17*(g-3+w18))*S^(-w19)
         S' = S*k, với k lấy tối thiểu 1 khi g >= 3
t >= 1   nếu quên
         S' = min(w11*D^(-w12)*((S+1)^w13-1)*exp((1-R)*w14), S/exp(w17*w18))
         nếu nhớ
         S' = S*(1+exp(w8)*(11-D)*S^(-w9)*(exp((1-R)*w10)-1)*h*b)
         h = w15 khi Hard, b = w16 khi Easy, còn lại bằng 1
I = clamp(round_even((S'/F)*(0.90^(1/d)-1)), 1, 36500) ngày
```

S tối thiểu 0.001 ngày. A(4) trong phép kéo D về trung bình dùng giá trị chưa chặn. Khoảng dài làm tròn gần nhất, đúng nửa chọn số chẵn. Tính R theo ngày tròn đã qua, không theo số lần qua nửa đêm. Với thời gian liên tục t=S thì R=0.9. Mục tiêu 90% là tham số mô hình. Để kết luận về hiệu quả học thực tế cần nghiên cứu người học, đo nhớ lại sau khoảng trễ và so sánh nhóm đối chứng.

| Trạng thái trước | Again | Hard | Good | Easy |
|---|---|---|---|---|
| Mới hoặc Learning 0 | 1 phút, bước 0 | 5 phút 30 giây, bước 0 | 10 phút, bước 1 | Review I |
| Learning 1 | 1 phút, bước 0 | 10 phút, bước 1 | Review I | Review I |
| Review | Relearning 0, 10 phút | Review I | Review I | Review I |
| Relearning 0 | 10 phút, bước 0 | 15 phút, bước 0 | Review I | Review I |

## Chuỗi kiểm thử thực tế

Trích từ test_fsrs.exe, tháng 01/2026 UTC, làm tròn 6 chữ số. R trước lượt đầu quy ước 0. Chuỗi kiểm thử trực tiếp scheduler có một lượt ôn sớm ngày 15 để kiểm tra nhánh quên. Giao diện Scheduled chỉ xếp thẻ đã đến hạn hoặc mới.

| Ngày và giờ | Rating | D mới | S mới | R trước | Hạn mới |
|---|---|---:|---:|---:|---|
| 01 00:00 | Good | 2.118104 | 2.306500 | 0 | 01 00:10 |
| 01 00:10 | Good | 2.111214 | 2.306500 | 1 | 03 00:10 |
| 05 00:10 | Hard | 4.748285 | 10.654848 | 0.857986 | 16 00:10 |
| 15 00:10 | Again | 8.259025 | 1.431972 | 0.904298 | 15 00:20 |
| 15 00:20 | Hard | 8.829488 | 0.854194 | 1 | 15 00:35 |
| 15 00:35 | Good | 8.815887 | 0.906875 | 1 | 16 00:35 |
| 20 00:35 | Easy | 8.405440 | 6.281873 | 0.750990 | 26 00:35 |

Đáp án cố định tính độc lập bằng C++ long double từ công thức nguồn, với số ngày 0, 0, 4, 10, 0, 0, 5. Dùng expm1 cho nhánh nhớ, chọn bước và hạn thủ công. Test không gọi scheduler để sinh đáp án. Sai số tuyệt đối D/S/R dưới 1e-11, hạn khớp đến giây. Không chạy trực tiếp runtime Python. C++ dùng exp thay cho lũy thừa cơ số math.e nên có thể sai khác ở chữ số cuối. Giới hạn năm 1970–3000, từ chối thời gian ngược và trạng thái ngoài cấu hình cố định.

## Chi phí thực thi

Gọi F là tổng số Favorites mọi người, f là số của người hiện tại, M là số dòng lịch, q là số thẻ đến hạn, B là số byte nội dung thẻ được tạo, T là số byte của tệp lịch.

- FavoriteManager::list quét O(F). Tra Resource bằng bảng băm trung bình O(1), tra lịch bằng std::map O(log(M+1)) cho mỗi thẻ. Cả summary và start dùng chung đường lọc và sắp, tổng O(F + f log(M+1) + q log q). Lúc tạo phiên thêm O(B) để tạo và sao chép thẻ. Bộ nhớ phụ O(f+B).
- Thêm cuối và lấy đầu danh sách O(1) theo số nút, có chi phí sao chép nội dung. Một phép tính FSRS và bốn preview đều O(1). Tra và cập nhật khóa O(log(M+1)).
- Khi kho sạch, một lượt ghi lại toàn bộ review_state.txt. Tuần tự hóa và ghi O(T), RAM phụ O(T), cộng chi phí hệ thống tệp. Không ghi lại các bảng học liệu khi chỉ chấm. Xóa Resource duyệt O(M) dòng lịch và còn sao chép, kiểm tra kho staged như luồng xóa hiện có. Chưa đo độ trễ trên kho lịch lớn.

## Tệp liên quan và lệnh tái hiện

- API và điều phối trong include/pbl2/{Application,Rating}.h và src/application/{Application.cpp,ApplicationService.h,ApplicationService.cpp}.
- Domain trong src/domain/{FsrsScheduler,ReviewSession,Time}.{h,cpp}. Kho trong src/storage/{DataStore.h,DataStore.cpp,FileStorage.cpp}.
- Giao diện trong apps/raylib/app/{AppController,StudyActions}.cpp và apps/raylib/screens/{BackendScreen.h,MainScreen.h,MainScreen.cpp,StudyScreen.cpp}.
- Build và test trong CMakeLists.txt, tests/test_{fsrs,credentials,storage_recovery,raylib_state}.cpp. Tài liệu trong README.md, docs/{backend_api.md,data_format.md,fsrs.md,py-fsrs-LICENSE.txt}.

```powershell
cmake --build build-raylib --parallel 4
ctest --test-dir build-raylib --output-on-failure -j 2
.\build-raylib\test_fsrs.exe
$env:PBL2_REDUCE_MOTION='0'
.\build-raylib\test_raylib_state.exe --ui-review build-raylib/frames database
$env:PBL2_REDUCE_MOTION='1'
.\build-raylib\test_raylib_state.exe --ui-review build-raylib/no-motion database
Remove-Item Env:PBL2_REDUCE_MOTION
```

Windows MinGW Release đạt 11/11 nhóm gồm backend, fsrs, algorithms, storage, storage_recovery, api, search, credentials, workflow, raylib_state và raylib_render. Kiểm tra cả dừng tiến trình sau commit một lượt và giữa giao dịch xóa học liệu có lịch. Một lượt còn ở RAM chưa flush có thể mất nếu tắt cưỡng bức. Không có cơ chế tự phát lại lệnh chấm sau khởi động.

Ảnh raylib lấy từ fixture có cùng R003 ở 1366×768 và 1920×1080. Kiểm tra thêm 800×560, cuộn ví dụ dài, bàn phím và chuột mô phỏng, hai vai trò và chế độ giảm chuyển động. Máy báo DPI 1×1. Chưa xác nhận trên màn hình thật 125% hoặc 150%.
