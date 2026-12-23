# Viết lại báo cáo PBL2 từ sản phẩm thực tế

Em là thành viên nhóm thực hiện đề tài **Xây dựng hệ thống quản lý và tra cứu kho học liệu tiếng Nhật**. Hãy viết một báo cáo để người lần đầu nghe về đồ án, chưa dùng ứng dụng, chưa đọc code, chưa biết GitHub và có thể chưa học tiếng Nhật vẫn hiểu nhóm đã xây dựng gì. Sau khi đọc, họ phải mô tả được một người học làm gì với sản phẩm, quản trị viên phụ trách việc gì, dữ liệu liên hệ thế nào, nhóm đã giải quyết những bài toán lập trình nào và sản phẩm trông ra sao khi chạy.

Hãy lập kế hoạch rồi thực hiện ngay trong cùng nhiệm vụ. Bàn giao **PBL2_Ke_hoach_viet_lai.md** và **PBL2_Bao_cao_viet_lai.docx**. Giữ nguyên mẫu, báo cáo cũ, mã nguồn và kho dữ liệu gốc. Sáu skill đã cài gồm doc-coauthoring, documentation-and-adrs, clarity, archify, humanizer-vi và docx. Đọc hướng dẫn của từng skill khi đến công việc tương ứng.

## 1. Xây dựng nội dung độc lập

Bắt đầu từ quy định môn học, mã nguồn và dữ liệu của phiên bản đang bàn giao. Tìm điểm vào ứng dụng, cách khởi chạy, vai trò, màn hình, thao tác chuyển màn hình, các tệp dữ liệu được nạp, quy tắc nghiệp vụ và bộ kiểm thử. Chạy ứng dụng với dữ liệu thử để kiểm tra những luồng sẽ mô tả và lấy ảnh thật. Đối chiếu bản thiết kế với hiện thực khi cần hiểu một quyết định.

Dùng **documentation-and-adrs** ghi bằng chứng trong kế hoạch làm việc: chức năng nào đã quan sát được, tệp hoặc hàm nào thực hiện, dữ liệu nào chứng minh, điều nào mới chỉ dự kiến. Commit, tên nhánh, lệnh build, đường dẫn, tên test, mã sự kiện và chuỗi log phục vụ việc kiểm chứng ở đây. Trong báo cáo, viết kết quả theo ý nghĩa đối với người sử dụng. Chỉ đưa chi tiết lập trình vào đoạn mà người đọc thực sự cần nó để hiểu một cơ chế. Chỉ công bố số liệu đã kiểm chứng cho phiên bản đang mô tả.

**Tự lập dàn ý và viết từ trang trắng.** Hai tài liệu Word có vai trò riêng:
- Với **[NHÓM 1] - BÁO CÁO PBL2.docx**, dùng **docx** để khảo sát và giữ hình thức trình bày cùng thông tin hành chính đã xác nhận trên bìa. Có thể tạo bản sao, giữ cấu trúc Word cần cho định dạng rồi thay toàn bộ thân bài, hình, bảng và trường mục lục. Nội dung, ví dụ, thứ tự lập luận, tên chương, kết luận và mô hình dữ liệu của mẫu đều phải được xác lập lại từ sản phẩm.
- Với **PBL2_Bao_cao_hoan_chinh.docx**, chỉ đối chiếu sau khi đã có bản viết mới để phát hiện lỗi còn lặp. Tránh bắt đầu bằng việc sửa câu, đổi từ hoặc tái sử dụng một đoạn của bản này. Các ví dụ người dùng góp ý là dấu hiệu của lỗi trên toàn văn.

## 2. Tổ chức bài theo điều người đọc cần hiểu

Dùng **doc-coauthoring**. Trong kế hoạch, với mỗi phần, ghi câu hỏi của người đọc, luận điểm, bằng chứng và hình minh họa cần có. Tự chọn số chương và độ dài theo nội dung thực tế. Giữ các phần hành chính và yêu cầu học phần. Tổ chức mạch đọc từ bài toán thực tế → người sử dụng và chức năng → tổ chức dữ liệu → thiết kế OOP, cấu trúc dữ liệu và thuật toán → kết quả kiểm chứng → **chương cuối giới thiệu giao diện bằng ảnh thật**, sau đó đến kết luận và tài liệu tham khảo.

Dùng **clarity** trong khi viết. Mỗi phần bắt đầu ở chỗ người đọc đã hiểu. Trước khi nêu quy tắc, cho họ biết ai gặp tình huống này, họ muốn làm gì, hai đối tượng có liên hệ gì. Sau đó giải thích chương trình xử lý thế nào và vì sao người dùng cần cách xử lý đó. Ví dụ chỉ xuất hiện khi làm rõ một ý mới. Chọn tình huống riêng cho từng vấn đề, tránh kéo một mã học liệu qua mọi chương.

- **Ngôn ngữ của kho:** Báo cáo viết bằng tiếng Việt. Giữ nguyên chữ Nhật, cách đọc và nghĩa tiếng Anh đúng theo dữ liệu thật và giao diện. Khi dịch để giúp người Việt hiểu, ghi rõ đó là lời diễn giải của nhóm. Chẳng hạn, nếu đối chiếu đúng bản ghi, có thể viết “Khi tra 学校, người học thấy cách đọc がっこう và nghĩa tiếng Anh ‘school’ (trường học).” Trong đoạn giới thiệu như vậy, tên từ đã đủ để nhận biết đối tượng.
- **Định danh:** Gọi đối tượng theo cách người đọc nhận biết, chẳng hạn “mục từ 学校”, “câu hỏi luyện đọc”, “danh sách yêu thích của người học”. Dành mã bản ghi cho mục giải thích cách lưu và nối dữ liệu khi nó thật sự cần thiết. Trước khi đưa mã, giải thích vì sao chương trình phải nhận diện cùng một học liệu qua nhiều tệp. Nếu cần minh họa, đưa một ví dụ ngắn có tên cột và tên đối tượng.
- **Quy tắc nghiệp vụ:** Ví dụ về cách lập luận, cần kiểm tra lại trên sản phẩm trước khi dùng: “Quản trị viên phụ trách cập nhật kho dùng chung. Một câu hỏi luyện đọc có thể liên kết với mục từ đang được hỏi. Nếu xóa mục từ trong lúc câu hỏi vẫn còn liên kết, câu hỏi sẽ mất nguồn học liệu đi kèm. Vì vậy, khi quản trị viên yêu cầu xóa, chương trình kiểm tra xem mục từ còn được câu hỏi nào sử dụng hay không.” Mô tả kết quả và thao tác tiếp theo đúng theo những gì ứng dụng hỗ trợ. Diễn đạt thông báo bằng tiếng Việt theo ý nghĩa. Nếu phải dẫn nhãn giao diện tiếng Anh để người đọc tìm nút trên ảnh, giải nghĩa ở lần đầu.
- **Chiều sâu kỹ thuật:** Chọn những quyết định đáng giải thích trong phiên bản thực tế. Với mỗi quyết định, nêu nhu cầu nghiệp vụ, cơ chế, lợi ích và giới hạn. Chẳng hạn, tra cứu theo mã và tìm theo một phần nội dung là hai bài toán khác nhau. Giải thích sự khác biệt đó trước khi giới thiệu bảng băm hoặc thuật toán so khớp. Nếu trình bày độ phức tạp, định nghĩa biến và nói rõ chi phí thuộc bước nào.

## 3. Vẽ ERD Chen và các sơ đồ kỹ thuật

Dùng **archify** để khảo sát và dựng sơ đồ phù hợp. Riêng phần mô hình dữ liệu phải có **ERD Chen đen trắng**, theo cách thể hiện của ảnh mẫu có hình chữ nhật, hình thoi và hình elip. Hai ảnh người dùng đưa chỉ dẫn cách thể hiện: ảnh có các thẻ màu gom nhóm không đạt yêu cầu. Tự xây mô hình từ dữ liệu và các ràng buộc trong chương trình. Không chép các tên trường, quan hệ hoặc lực lượng trong ảnh tham khảo.

Vẽ thực thể bằng hình chữ nhật, quan hệ bằng hình thoi có tên, thuộc tính bằng elip, gạch chân khóa và ghi bội số tối thiểu–tối đa ở đúng hai đầu. Kiểm tra các liên kết tùy chọn, quan hệ nhiều–nhiều và điều kiện loại trừ giữa các loại học liệu nếu có. Chỉ dùng ký hiệu đặc biệt cho thực thể yếu hoặc thuộc tính đa trị khi dữ liệu thực sự có ý nghĩa đó. Nếu archify không xuất được Chen đúng ký hiệu, dùng Graphviz/SVG hoặc công cụ vector thích hợp để hoàn thiện ERD. Khi sơ đồ quá rộng, trình bày một sơ đồ tổng thể và tách hình chi tiết theo miền nghiệp vụ. Xuất hình tĩnh rõ khi in A4.

Đặt gần ERD một đoạn hướng dẫn đọc một liên kết thật theo cả hai chiều. Sơ đồ lớp UML mô tả quan hệ giữa các lớp C++. Sơ đồ khối mô tả một luồng có bước xử lý và nhánh quyết định. Dùng từng loại hình đúng câu hỏi cần trả lời và đối chiếu từng hình với sản phẩm.

## 4. Chương cuối phải cho thấy ứng dụng chạy như thế nào

Kiểm kê mọi màn hình người học và quản trị viên có thể mở trong phiên bản này. Đối chiếu điều hướng trong mã nguồn với lúc chạy. Bao phủ từng màn hình chức năng riêng biệt, kể cả màn chi tiết, thao tác quản trị và màn hình kết quả. Chỉ gộp trạng thái gần giống khi vẫn chỉ ra được khác biệt. Sắp ảnh theo hành trình thực hiện công việc của từng vai trò. Có thể chia thành các mục như đăng nhập, tra cứu và xem chi tiết, lưu và ôn tập, làm bài và xem kết quả, quản lý học liệu nếu phiên bản hiện tại có các chức năng đó.

Với mỗi màn hình, chèn ảnh chụp thật từ ứng dụng hoặc ảnh có sẵn đã xác minh đúng phiên bản. Viết đoạn dẫn ngắn cho biết ai đi đến màn hình này từ đâu và để làm gì. Chỉ ra thao tác chính, kết quả người dùng nhìn thấy và cách chuyển sang bước tiếp theo. Chú thích gọi tên chức năng cụ thể. Chụp dữ liệu thử dễ đọc, giữ đúng tỷ lệ, cỡ chữ và đủ ngữ cảnh. Có thể ghép cặp “thao tác – kết quả” nếu cả hai ảnh vẫn đọc được trên trang in.

Nếu môi trường thiếu giao diện đồ họa, thử chế độ hiển thị ảo hoặc cơ chế chụp có sẵn của dự án. Dùng dữ liệu thử riêng cho thao tác thay đổi dữ liệu. Nếu vẫn thiếu ảnh, hoàn thành phần có căn cứ, liệt kê **chính xác màn hình còn thiếu, vai trò và đường thao tác để nhóm chụp** trong kế hoạch. Báo rõ tình trạng chương này khi bàn giao. Không dùng mockup hoặc ảnh AI để đại diện cho ứng dụng thật.

## 5. Kiểm tra trước khi giao

- **Đọc như người ngoài dự án.** Dùng bước đọc thử của doc-coauthoring. Nếu có thể, cho một lượt đọc độc lập chỉ thấy báo cáo. Yêu cầu họ kể lại ứng dụng phục vụ ai, người học nhìn thấy ngôn ngữ nào, vì sao một thao tác xóa có thể bị từ chối, một quan hệ trên ERD có ý nghĩa gì và họ sẽ mở màn hình nào để làm một việc cụ thể. Yêu cầu chỉ đúng câu hoặc hình gây vướng, rồi sửa tại chỗ.
- **Rà toàn văn bằng humanizer-vi.** Soát cả tiêu đề, bảng, chú thích, lời mở đầu và kết luận. Tìm những đoạn mở đầu bằng mã bản ghi, tên lớp, log tiếng Anh hoặc thông tin Git khi người đọc còn thiếu bối cảnh. Thay bằng đối tượng và hành động cụ thể. Giữ thuật ngữ cần thiết ở phần chuyên môn, thống nhất tên gọi Việt–Anh–Nhật, sửa dấu câu sát văn bản tiếng Nhật và bỏ những nhận xét chung như “nâng cao hiệu quả” nếu không chỉ ra được thay đổi cụ thể.
- **Kiểm tra bản Word đã kết xuất bằng docx.** So bìa, lề từng section, phông chữ, tiêu đề, khoảng cách, chú thích, đầu/chân trang và số trang với hình thức mẫu. Theo yêu cầu trực tiếp của nhóm, toàn bộ bảng dùng tông đen trắng, viền và chữ đen, tiêu đề bảng rõ khi in; nếu hàng đầu dùng nền đen thì dùng chữ trắng. Kiểm tra cả màu do table style hoặc theme tự áp. Giữ màu thật của ảnh chụp ứng dụng. Cập nhật mục lục, danh mục hình, danh mục bảng và tham chiếu. Xem lại từng trang sau khi kết xuất, nhất là ERD và chương giao diện. Sửa lỗi tràn lề, chữ Nhật mất nét, ảnh quá nhỏ, chú thích tách hình, trang trắng và tiêu đề dính chữ.
- **Bàn giao** hai tệp, kèm trạng thái ngắn về ERD, số màn hình thực tế đã minh họa trên tổng số màn hình đã kiểm kê và phần còn cần nhóm xác nhận nếu có.
