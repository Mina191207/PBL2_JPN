# PBL2_JPN

PBL2_JPN là ứng dụng desktop học tiếng Nhật chạy offline, viết bằng C++17 và raylib. Bản Windows đóng gói font Noto Sans JP và hình minh họa cùng ứng dụng.

![Màn hình sổ tay học tiếng Nhật của PBL2_JPN](docs/images/study-notebook.jpg)

## Chức năng

- **Learner** tra cứu từ vựng, kanji và ngữ pháp theo từ, cách đọc hoặc nghĩa. Người học có thể xem bảng hiragana và katakana, lưu mục yêu thích, mở lại lượt tìm, ôn bằng thẻ và làm quiz theo cấp JLPT.
- **Admin** quản lý học liệu, cấp độ, ngân hàng câu hỏi và tài khoản. Admin có thể nhập hoặc xuất gói học liệu từ thư mục cục bộ.

[Xem màn tra cứu của Learner](docs/images/search-library.png)

## Build trên Windows

Cài các gói sau trong terminal **MSYS2 UCRT64**.

```sh
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-make \
  mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-pkgconf \
  mingw-w64-ucrt-x86_64-libsodium mingw-w64-ucrt-x86_64-raylib
```

Mở PowerShell tại thư mục gốc của repo. Nếu MSYS2 được cài ở vị trí khác, sửa đường dẫn `$ucrt64` cho khớp.

```powershell
$ucrt64 = "C:/msys64/ucrt64"
$env:Path = "$ucrt64/bin;$env:Path"
cmake -S . -B build-raylib -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$ucrt64" -DPBL2_BUILD_RAYLIB=ON -DPBL2_BUILD_EXAMPLE=ON -DBUILD_TESTING=ON
cmake --build build-raylib --parallel
```

## Chạy ứng dụng

Review của Learner mặc định dùng FSRS-6. Xem [thuật toán, kiểm thử và demo 90 giây](docs/fsrs.md) và [định dạng lịch cá nhân](docs/data_format.md).

Thư mục `database/` chứa học liệu và dữ liệu mẫu. Với checkout mới, tạo bản sao làm việc để app lưu lịch sử, Favorites và kết quả quiz ngoài các tệp mẫu của Git.

```powershell
if (-not (Test-Path -LiteralPath ".\local-data")) {
    New-Item -ItemType Directory -Path ".\local-data" | Out-Null
    Get-ChildItem -LiteralPath ".\database" -File -Filter "*.txt" |
        Copy-Item -Destination ".\local-data"
}
.\build-raylib\pbl2_app.exe --data-dir ".\local-data"
```

Nếu đang sử dụng kho có sẵn trong `database/`, chạy `.\build-raylib\pbl2_app.exe --data-dir ".\database"`. Mỗi thư mục dữ liệu chỉ mở được trong một phiên app tại một thời điểm. Để tạo kho trống và tài khoản Admin đầu tiên, truyền đường dẫn tới một thư mục rỗng rồi chọn **Create database** trên màn hình khởi động.

## Kiểm thử

```powershell
ctest --test-dir build-raylib --output-on-failure
```

Với cấu hình trên, CTest chạy 10 bài, gồm kiểm thử backend, lưu trữ, tìm kiếm, xác thực, luồng giao diện và render raylib trên Windows. Kiểm thử dùng dữ liệu tạm.

## Cấu trúc dự án

| Thư mục | Nội dung |
| --- | --- |
| `apps/raylib/` | Màn hình, điều khiển giao diện và tích hợp backend |
| `include/pbl2/` | API C++ và kiểu dữ liệu công khai |
| `src/` | Nghiệp vụ, thuật toán tìm kiếm và lưu trữ TXT |
| `database/` | Học liệu, dữ liệu mẫu và ghi nhận nguồn |
| `assets/` | Font, giấy phép font và minh họa |
| `tests/`, `examples/` | Kiểm thử và ví dụ sử dụng API |
| `docs/` | Tài liệu kỹ thuật và ảnh giao diện |

`build-raylib/`, `local-data/` và `outputs/` chứa bản dựng, dữ liệu làm việc và kết quả sinh cục bộ.

## Tài liệu và ghi nhận nguồn

- [Kiến trúc backend](docs/backend_architecture.md) và [hợp đồng API](docs/backend_api.md)
- [Định dạng dữ liệu TXT](docs/data_format.md) và [nguồn học liệu](database/NGUON_DU_LIEU.md)
- [Hệ thống thiết kế](DESIGN.md) và [giấy phép font Noto Sans JP](assets/fonts/OFL.txt)
