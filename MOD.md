# Telegram Desktop mod để rep khách

Bản nền: tdesktop v7.5.1, commit ba156448df18114601c1ede75cfc7a654a553ed1. Nhánh mod: mod/main. Mỗi tính năng có một commit riêng; nếu tắt tính năng thì hành vi gốc được giữ nguyên. Mã riêng nằm trong Telegram/SourceFiles/mod, namespace Mod.

## Tính năng

| Tên | ID công tắc | Mặc định | Mô tả / trạng thái | Commit (tiêu đề) |
| --- | --- | --- | --- | --- |
| Khung mod | Không có | — | Mục Mod rep khách trong Experimental, chưa có công tắc. | mod(core): add isolated mod framework and Release build |
| Giữ cuộn | mod-keep-chat-list-scroll | Bật khi triển khai | Không nhảy danh sách lên đầu sau khi gửi; chưa triển khai. | Chưa có |
| Gửi và sang khách tiếp theo | mod-send-next | Bật khi triển khai | Phím gửi + chuyển và phím chuyển không gửi; chưa triển khai. | Chưa có |
| Thời gian chờ | mod-waiting-badge | Bật khi triển khai | Nhãn thời gian ở dòng chat riêng; chưa triển khai. | Chưa có |

## Điểm nối vào mã gốc

| File | Hàm / vị trí | Marker | Lý do |
| --- | --- | --- | --- |
| Telegram/SourceFiles/settings/settings_experimental.cpp | SetupExperimental, danh sách categories | &#91;mod:core&#93; | Dùng tiêu đề và danh sách ID từ Mod. |

Đối chiếu marker:

~~~sh
git grep -n '\[mod[:]' -- Telegram
~~~

Telegram/CMakeLists.txt chỉ thêm một dòng include(cmake/mod.cmake); đây là khai báo nguồn, không phải hook tính năng.

## Thêm tính năng

1. Tạo mod_<tên>.h/.cpp trong Telegram/SourceFiles/mod/ và khai báo ở Telegram/cmake/mod.cmake.
2. Khai báo công tắc base::options::toggle có defaultValue = true, ID bắt đầu bằng mod-, hằng số và chữ tiếng Việt trong mod_options.*. Thêm ID vào ExperimentalOptionIds().
3. Thêm điểm nối ngắn nhất vào mã gốc, đánh dấu theo bảng trên. Không xóa hành vi gốc; công tắc tắt phải giữ nguyên hành vi đó.
4. Dùng mod_needs_reply cho định nghĩa khách cần rep khi module đó đã có. Không lặp logic.
5. Cập nhật hai bảng và checklist. Commit riêng với tiêu đề mod(<tên>): ... rồi build trên GitHub Actions.
6. Chạy lại các tình huống kiểm tra trên Windows bằng tài khoản phụ hoặc Saved Messages nếu phù hợp. Không gửi thử cho khách thật.

## Cập nhật nền Telegram

1. Fetch tag upstream mới. Rebase trên nhánh tạm bằng git rebase --onto <tag mới> <tag cũ> <nhánh tạm>.
2. Xử lý xung đột ở các hook theo bảng. Nếu điểm nối đổi tên hoặc chuyển chỗ, tìm chỗ tương đương và cập nhật bảng.
3. Đối chiếu marker thật với bảng. Chép win.yml mới rồi áp lại cấu hình Windows x64 Release, cache Release và quy trình đóng gói có mật khẩu. Đổi khóa cache khi script prepare thay đổi.
4. Build và chạy lại checklist ở cả hai giai đoạn trước khi cập nhật bản portable. Bản mod không tự cập nhật, nên chủ động cập nhật để nhận bản vá bảo mật.

## Build và giao bản portable

- Chỉ build hoặc kiểm tra lỗi biên dịch trên GitHub Actions. Không cài bộ công cụ, chạy prepare hoặc build trên máy người dùng. Nếu buộc phải dùng máy đó: chỉ Git có sẵn, clone nông không có submodule, dưới 1 GB, thư mục riêng và xóa khi xong. Hỏi trước khi tải artifact.
- Thiết lập Actions và các repository secrets TG_API_ID, TG_API_HASH, ARTIFACT_PASSWORD. Không dán giá trị vào chat, commit hay log. Chỉ tải lên .7z có mật khẩu và mã hóa tên file; không tải lên Telegram.exe rời, Updater.exe, cache build của ứng dụng hay CMakeCache.txt.
- Đối chiếu SHA-256 của exe với log hoặc bản tóm tắt Actions. Để người dùng tự nhập mật khẩu giải nén, tự quyết định khi SmartScreen cảnh báo về exe chưa ký và tự đăng nhập.
- Trước khi mở lần đầu, tạo thư mục rỗng TelegramForcePortable cạnh Telegram.exe trong thư mục mod riêng. Không đọc, sao chép hay ghi vào tdata và exe của Telegram chính thức. Khi cập nhật chỉ thay exe của mod, giữ dữ liệu portable.
- Gỡ: đăng xuất trong bản mod rồi xóa thư mục mod. Không đụng đến bản chính thức.

## Checklist khung mod

- [ ] Actions Windows x64 Release xanh; artifact .7z được khóa và có SHA-256 của Telegram.exe.
- [ ] Mở bản portable và thấy mục Mod rep khách trống trong Experimental.
- [ ] Ghi link nhánh, link Actions, SHA-256, phím tắt (chưa thêm ở bước này) và những mục chưa kiểm được.
