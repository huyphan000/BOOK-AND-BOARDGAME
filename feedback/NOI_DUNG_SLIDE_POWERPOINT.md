# Nội dung chi tiết từng Slide PowerPoint — Nhiệm vụ Module Đánh giá Khách hàng (`Feedback`)

> **Bố cục chuẩn theo file mẫu Đồ án OOP (ThS. Phạm Xuân Hiển — KHTN ĐHQG-HCM).**  
> Bạn chỉ cần copy nội dung từng khung dưới đây dán thẳng vào PowerPoint/Canva, chèn 3 hình UML Ultra-HD đã có sẵn và chụp vài đoạn code + màn hình chạy `main.cpp` theo đúng chỉ dẫn là xong trọn bộ slide cực chuyên nghiệp!

---

## PHẦN 0: Nội dung đóng góp vào Slide chung đầu bài của cả nhóm

### Ô của bạn trong Slide **Danh sách thành viên** *(giống trang 2 file mẫu)*
> **Thành viên X – Module Đánh giá & Phản hồi Khách hàng (`Feedback`)**  
> Xây dựng hệ thống quản lý đánh giá khách hàng hoàn toàn độc lập theo mô hình hướng đối tượng cho cửa hàng cho thuê Board Game & thuê/mua/thu mua Truyện tranh. Thiết kế lớp cơ sở trừu tượng `Feedback`, 2 nhánh kế thừa đa tầng (`RentalFeedback`, `ServiceFeedback`) với **8 lớp con nghiệp vụ tại cửa hàng**, hệ thống ngoại lệ tự định nghĩa (`FeedbackException`), hệ thống tích điểm đổi Voucher (`RewardSystem`) và lớp quản lý đa hình `FeedbackManager` (Luật Bộ Ba, Undo, biểu đồ sao, chống spam, lưu/đọc file & xuất CSV). Thực hiện demo độc lập, vẽ 3 sơ đồ UML phân tích và trình bày phần phụ trách.

### Ô của bạn trong Slide **Mục tiêu của mỗi Thành Viên** *(giống trang 5 file mẫu)*
> **[Tên của bạn]**  
> Xây dựng module Đánh giá khách hàng (`Feedback`) độc lập cho 8 nghiệp vụ tại cửa hàng (mua/thuê/thu mua truyện, thuê Board Game, chơi tại bàn, hội viên, quầy cafe, hỗ trợ đổi trả); tự động chấm điểm trọng số, phân mức sự cố, tích điểm đổi Voucher, phát hiện đánh giá bất thường và xuất báo cáo Excel.

---

## PHẦN 1: Bắt đầu phần trình bày riêng của bạn (16 Slide chuẩn mẫu)

### Slide 1 — Trang bìa phân mục cá nhân *(giống trang 8 / 37)*
- **Khung tiêu đề:** `Thành viên [Số] — [Họ và tên của bạn]`
- **Dòng phụ:** `Module Quản lý Đánh giá Khách hàng (Feedback)`

---

### Slide 2 — Tổng quan nhiệm vụ & Kiến trúc Module *(giống trang 9 / 38 / 127)*
**Nội dung dán vào khung chữ:**
- **Thiết kế 100% độc lập:** Module `Feedback` được tách riêng hoàn toàn trong thư mục `feedback/` (28 file `.h`/`.cpp`), không phụ thuộc vào module của thành viên khác, có `main.cpp` chạy độc lập.
- **Cấu trúc kế thừa 3 tầng (11 lớp nghiệp vụ):**
  - **Tầng 0 (Abstract):** Lớp cơ sở trừu tượng `Feedback` gom 9 thuộc tính chung và 5 phương thức thuần ảo (`= 0`).
  - **Tầng 1:** 2 lớp con trực tiếp (`ComicPurchaseFeedback`, `BuybackFeedback`) và 2 lớp trung gian trừu tượng (**`RentalFeedback`**, **`ServiceFeedback`**).
  - **Tầng 2:** 6 lớp con chuyên biệt tại cửa hàng (`ComicRentalFeedback`, `BoardGameRentalFeedback`, `TableSessionFeedback`, `MembershipFeedback`, `CafeDrinkFeedback`, `SupportFeedback`).
- **Mở rộng quản lý & vận hành:** Tích hợp lớp quản lý đa hình `FeedbackManager` (`vector<Feedback*>` + Luật Bộ Ba + Thùng rác Undo), lớp tích điểm đổi Voucher `RewardSystem` và cây ngoại lệ tự định nghĩa `FeedbackException` kế thừa `std::exception`.

---

### Slide 3 — Slide chuyển mục *(giống trang 10 / 39)*
- **Tiêu đề lớn:** `Mô tả sơ đồ quan hệ & Kiến trúc lớp`

---

### Slide 4 — Sơ đồ quan hệ *(giống trang 11 / 40)*
- **Tiêu đề:** `Sơ đồ quan hệ`
- **Hình cần chèn (bản Ultra-HD 3360px):** `slide1_so_do_quan_he.png`
- **Ý nói nhanh khi chiếu slide (30 giây):**
  - Toàn hệ thống lấy `Feedback` làm lớp cơ sở trừu tượng ở trung tâm.
  - Chia 2 nhánh kế thừa đa tầng cân đối: `RentalFeedback` (2 lớp cho thuê) và `ServiceFeedback` (4 lớp dịch vụ tại cửa hàng) — **không có mua Board Game, không có giao hàng/sự kiện**, đúng 100% nghiệp vụ thực tế của quán.
  - `FeedbackManager` sở hữu danh sách đa hình `vector<Feedback*>` (Composition `1..*`), phối hợp với `RewardSystem` để đổi Voucher và dùng `FeedbackException` để kiểm soát lỗi.

---

### Slide 5 — Phạm vi truy xuất *(giống trang 12 / 41)*
- **Tiêu đề:** `Phạm vi truy xuất`
- **Hình cần chèn (bản Ultra-HD 3360px):** `slide2_pham_vi_truy_xuat.png`
- **Ý nói nhanh khi chiếu slide:**
  - `- private` (vùng hồng): 9 dữ liệu cốt lõi (`id_`, `rating_`, `status_`...) đóng gói kín, ngay cả lớp con cũng không được gán bừa.
  - `# protected` (vùng vàng): Các hàm kiểm tra/tiện ích dùng chung cho 8 lớp con (`validateRating`, `clampScore`, `escapeField`, `displayDetails`).
  - `+ public` (vùng xanh): Giao diện chuẩn để `main()`, `FeedbackManager`, `RewardSystem` thao tác.
  - `friend operator<<`: Cho phép in trực tiếp đối tượng bằng `cout << *fb;`.

---

### Slide 6 — Phân tầng dữ liệu (Tầng 1 & Tầng 2) *(giống trang 13 / 42)*
- **Tiêu đề:** `Phân tầng dữ liệu (Tầng 1 & Tầng 2)`
- **Hình cần chèn (bản Ultra-HD 3360px):** `slide3_phan_tang_du_lieu.png`
- **Ý nói nhanh khi chiếu slide:**
  - **Tầng 0:** `Feedback` giữ thông tin chung của mọi đánh giá.
  - **Tầng 1:** Tách nhánh thuộc tính chung cho nhóm Thuê (`rentalDays_`, `durationEnough_`) và nhóm Dịch vụ tại quán (`staffAttitude_`, `waitTimeMinutes_`).
  - **Tầng 2:** Mỗi lớp con chỉ cần bổ sung đúng 2–3 thuộc tính đặc thù của riêng nó, tránh lặp code hoàn toàn.

---

### Slide 7 — Tổng quan 4 tính chất OOP *(giống trang 14 / 43 / 115)*
Giữ nguyên 4 khung màu chuẩn file mẫu:
1. **Tính Đóng Gói (Encapsulation):** Che giấu 9 thuộc tính trong `private`, kiểm soát truy cập qua `get`/`set` và ngoại lệ `FeedbackException`.
2. **Tính Kế Thừa (Inheritance):** Kế thừa đơn (Tầng 1) & kế thừa đa tầng 3 cấp (Tầng 0 -> Tầng 1 -> Tầng 2) với 8 lớp con cụ thể.
3. **Tính Đa Hình (Polymorphism):** Con trỏ lớp cơ sở `vector<Feedback*>` + 5 hàm thuần ảo (`virtual ... = 0`) + `clone()` + `virtual ~Feedback()`.
4. **Tính Trừu Tượng (Abstraction):** Đạt đủ 3 cấp độ bài giảng (Access Modifiers, Abstract Base Class `= 0`, tách giao diện `.h` và cài đặt `.cpp`).

---

### Slide 8 — Bốn tính chất OOP: Tính Đóng Gói (Encapsulation) *(giống trang 15 / 116 / 132)*
- **Cột trái (Nội dung dán vào slide):**
  - Toàn bộ thuộc tính dữ liệu của `Feedback` (9 biến), `RentalFeedback`, `ServiceFeedback` và cả 8 lớp con đều đặt trong phạm vi **`private`**.
  - Bên ngoài chỉ đọc được qua hàm **`get...() const`** và thay đổi trạng thái qua các hàm có kiểm tra hợp lệ (`setRentalDays`, `replyByStore`, `resolve`, `approve`).
  - Mọi dữ liệu sai (ID rỗng, số sao ngoài `[1..5]`, số ngày thuê <= 0, phút chờ < 0) đều bị chặn ngay trong Constructor/Setter bằng ngoại lệ tự định nghĩa **`FeedbackException`** (`InvalidRatingException`, `InvalidFeedbackDataException`).
- **Cột phải (Chụp 2 đoạn code từ VS Code dán vào):**
  1. `Feedback.h` (khối `private:` 9 biến và `protected:` `validateRating`).
  2. `Feedback.cpp` (Constructor kiểm tra rỗng + hàm `validateRating` ném `InvalidRatingException`).

---

### Slide 9 — Bốn tính chất OOP: Tính Kế Thừa (Inheritance) *(giống trang 19–20 / 117 / 133)*
- **Cột trái (Nội dung dán vào slide):**
  - **Kế thừa đơn (Tầng 1):** `ComicPurchaseFeedback` và `BuybackFeedback` kế thừa trực tiếp từ `Feedback`.
  - **Kế thừa đa tầng 3 cấp (Ông -> Cha -> Con):**
    - Nhánh 1 (Cho thuê): `Feedback` -> `RentalFeedback` -> `ComicRentalFeedback`, `BoardGameRentalFeedback`.
    - Nhánh 2 (Dịch vụ tại quán): `Feedback` -> `ServiceFeedback` -> `TableSessionFeedback`, `MembershipFeedback`, `CafeDrinkFeedback`, `SupportFeedback`.
  - **Kế thừa ngoại lệ chuẩn C++:** `std::exception` -> `FeedbackException` -> 3 lớp lỗi chuyên biệt (`InvalidFeedbackDataException`, `InvalidRatingException`, `DuplicateFeedbackException`).
  - **Lợi ích:** Tái sử dụng toàn bộ dữ liệu chung, hàm `validateRating()`, khung `display()` và `serialize()` mà không cần viết lại ở 8 lớp con.
- **Cột phải (Chụp 3 đoạn code ngắn dán vào):**
  1. `RentalFeedback.h` + `BoardGameRentalFeedback.h`.
  2. `ServiceFeedback.h` + `MembershipFeedback.h`.
  3. `FeedbackException.h`.

---

### Slide 10 — Bốn tính chất OOP: Tính Đa Hình — Ghi đè (`override`) *(giống trang 23–24 / 59 / 118)*
- **Cột trái (Nội dung dán vào slide):**
  - Lớp cha `Feedback` định nghĩa các hàm ảo (`virtual ... = 0`) và hủy ảo (`virtual ~Feedback()`).
  - Cả **8 lớp con đều `override`** với công thức nghiệp vụ riêng biệt:
    - `ComicPurchaseFeedback`: bản sưu tầm ưu tiên chất lượng in & đóng gói (35% + 35%), thưởng **+20đ**.
    - `BoardGameRentalFeedback`: thiếu linh kiện phạt **-1.0đ**, báo mức **`CRITICAL`**, thưởng **+30đ**.
    - `MembershipFeedback`: hội viên VIP không gia hạn báo **`HIGH`**, nhắc quản lý chăm sóc riêng.
    - `CafeDrinkFeedback`: hương vị <= 1 sao báo **`CRITICAL`** kiểm tra nguyên liệu; chờ > 25 phút trừ điểm.
    - `SupportFeedback`: chưa giải quyết xong tại quầy phạt **-0.8đ**, báo quản lý xử lý trong 24h.
- **Cột phải (Chụp 2 đoạn code dán vào):**
  1. `Feedback.h` (5 hàm thuần ảo `= 0` + `clone() = 0`).
  2. So sánh nhanh hàm `calculateScore()` & `calculateRewardPoints()` của `BoardGameRentalFeedback.cpp` và `MembershipFeedback.cpp`.

---

### Slide 11 — Bốn tính chất OOP: Tính Đa Hình khi chạy (`vector<Feedback*>`) *(giống trang 26 / 63)*
- **Cột trái (Nội dung dán vào slide):**
  - `FeedbackManager` quản lý chung cả 8 loại đánh giá bằng **1 danh sách duy nhất**: `vector<Feedback*> list_` (và thùng rác `vector<Feedback*> trash_`).
  - Khi gọi `list_[i]->calculateScore()`, `list_[i]->evaluateSeverity()`, `list_[i]->calculateRewardPoints()` hoặc `cout << *list_[i]`, C++ dùng **bảng phương thức ảo (vtable)** để tự chạy đúng phiên bản của từng lớp con tại runtime.
  - **Luật Bộ Ba (Rule of Three) + `clone()`:** Khi sao chép/gán `FeedbackManager`, hàm ảo `other.list_[i]->clone()` tự nhân bản sâu đúng kiểu lớp con -> tránh hoàn toàn lỗi rò rỉ bộ nhớ và *Double Free*.
- **Cột phải (Chụp 2 đoạn code dán vào):**
  1. `FeedbackManager.cpp` (Copy Constructor dùng `clone()`, `operator=`, Destructor dùng `delete`).
  2. `RewardSystem.cpp` (vòng lặp gọi `list[i]->calculateRewardPoints()`).

---

### Slide 12 — Bốn tính chất OOP: Tính Trừu Tượng (Abstraction) *(giống trang 27 / 64 / 119 / 135)*
- **Cột trái (Nội dung dán vào slide — bám sát Lesson 6 của Thầy Hiển):**
  - **Cấp độ 1 (Che giấu bằng Access Modifiers):** Ẩn 9 biến lõi trong `private`, chỉ mở giao diện an toàn qua `public`.
  - **Cấp độ 2 (Lớp cơ sở trừu tượng `= 0`):** `Feedback`, `RentalFeedback`, `ServiceFeedback` đều là lớp trừu tượng (không thể khởi tạo trực tiếp `new Feedback(...)`), chỉ định nghĩa "hợp đồng hành vi" bắt buộc cho 8 lớp con.
    - Áp dụng **Template Method**: hàm `Feedback::display()` cố định khung in chung, ở giữa gọi hàm thuần ảo `displayDetails()` để lớp con tự điền chi tiết.
  - **Cấp độ 3 (Tách file `.h` và `.cpp`):** Toàn bộ 28 file đều tách riêng phần khai báo giao diện (`.h`) và cài đặt logic (`.cpp`).
- **Cột phải (Chụp 2 đoạn code dán vào):**
  1. `Feedback.h` (khai báo lớp trừu tượng với các hàm `= 0` và 3 hàm `protected` thuần ảo `displayDetails`, `getTag`, `serializeDetails`).
  2. `Feedback.cpp` (hàm `Feedback::display(ostream& os)` gọi `displayDetails(os)` ở giữa).

---

### Slide 13 — Tính bảo mật, khả năng tái sử dụng & mở rộng dữ liệu *(giống trang 32 / 69 / 120 / 136)*
Chia 3 khung giống trang 120 / 136:
- **1. Tính bảo mật & an toàn bộ nhớ:**
  - Dữ liệu gốc ẩn tuyệt đối trong `private`, mọi đầu vào sai đều bị chặn bởi `FeedbackException` ngay lúc khởi tạo.
  - Bảo vệ bộ nhớ Heap triệt để bằng `virtual ~Feedback()` + **Luật Bộ Ba (Rule of Three)** (`CopyCtor`, `operator=`, `~FeedbackManager`) cho cả `list_` và thùng rác `trash_`.
  - Mã hóa ký tự đặc biệt (`escapeField` cho `|`, `\n` và `escapeCSV`) chống lỗi hỏng file khi lưu/đọc.
- **2. Khả năng tái sử dụng:**
  - Module hoàn toàn độc lập, đóng gói sẵn trong thư mục `feedback/`, có thể gắn vào bất kỳ hệ thống cửa hàng nào mà không cần sửa code lõi.
  - 2 lớp trung gian `RentalFeedback` & `ServiceFeedback`, cùng `RewardSystem` và `FeedbackException` được tái sử dụng chung trên toàn hệ thống.
- **3. Khả năng mở rộng (Open/Closed):**
  - Khi cửa hàng mở thêm dịch vụ mới (VD: Đặt giữ truyện mới), chỉ cần tạo 1 lớp con kế thừa `Feedback` / `ServiceFeedback` và cài đặt 5 hàm ảo, **không cần sửa** logic tính điểm trung bình, báo cáo, biểu đồ sao hay bảng Voucher.

---

### Slide 14 — Kết quả chạy chương trình (`main.cpp`) *(giống trang 33 / 70 / 121 / 137)*
- **Tiêu đề:** `Kết quả Demo chương trình độc lập (feedback/main.cpp)`
- **Chụp 3–4 ảnh màn hình terminal khi chạy `.\feedback_app.exe` để ghép gọn trên slide:**
  1. **Ảnh 1:** Menu chính 13 chức năng + bấm `13` nạp 9 mẫu dữ liệu đủ 8 lớp con.
  2. **Ảnh 2:** Bấm `7` — Báo cáo tổng quan & **Biểu đồ phân bố sao (1*–5*)**.
  3. **Ảnh 3:** Bấm `10` — **Bảng tích điểm thưởng & Quy đổi Voucher** (`RewardSystem`) và bấm `11` — **Cảnh báo đánh giá bất thường `#FB08`** (sao gốc 1/5 nhưng điểm quy đổi 4.40/5.00, lệch 3.40 điểm!).
  4. **Ảnh 4:** Bấm `3 -> FB01 -> 5` (xóa vào Thùng rác) rồi bấm `12 -> 1` (**Hoàn tác xóa — Undo Delete**) + bấm `9` xuất file Excel `feedback_report.csv`.

---

### Slide 15 — Kết quả đạt được & Chức năng chính của dữ liệu *(giống trang 33–34 / 71–72)*
Chia 2 cột rõ ràng (giống trang 34):
- **Cột trái — Chức năng chính của dữ liệu:**
  1. **Quản lý đa hình thống nhất (CRUD):** Thêm, xem, tìm theo ID, sửa bình luận, phản hồi của quán, đóng sự cố, xóa mềm vào Thùng rác & Hoàn tác (`Undo`).
  2. **Phân loại chuẩn 8 nghiệp vụ tại cửa hàng:** Mua truyện, Thuê truyện, Thuê Board Game, Thu mua truyện cũ, Chơi tại bàn, Gói Hội viên, Quầy Cafe & Hỗ trợ đổi trả.
  3. **Chấm điểm thông minh & Cảnh báo sự cố:** Tự tính điểm theo trọng số từng loại, tự phân cấp `NORMAL / LOW / HIGH / CRITICAL` và đề xuất hướng xử lý cụ thể cho nhân viên.
  4. **Phân tích, Tích điểm & Chống Spam:** Bảng xếp hạng sản phẩm, Top hữu ích, Biểu đồ phân bố sao (1*–5*), Tích điểm đổi Voucher Đồng/Bạc/VIP, phát hiện lệch điểm & từ khóa spam.
  5. **Lưu trữ bền vững:** Lưu/đọc file `feedback_data.txt` (tự khôi phục đúng 8 lớp con) và xuất báo cáo Excel `feedback_report.csv` (chuẩn UTF-8).
- **Cột phải — Vấn đề thực tế giải quyết được:**
  - Giúp cửa hàng **không bỏ sót sự cố nghiêm trọng** (thiếu quân cờ Board Game, sách rách, khiếu nại chưa giải quyết, hội viên VIP sắp hủy gói).
  - **Khuyến khích khách hàng đánh giá trung thực** thông qua cơ chế thưởng điểm quy đổi Voucher.
  - **Lọc nhiễu dữ liệu đánh giá** nhờ phát hiện đánh giá lệch sao bất thường hoặc spam bình luận.
  - Hỗ trợ quản lý xuất báo cáo trực tiếp sang Excel chỉ bằng 1 thao tác.

---

### Slide 16 — Ưu điểm, Khó khăn & Hướng phát triển *(giống trang 35–36 / 73–74)*
*(Bạn có thể để gọn 2 slide: 1 slide Ưu điểm & Khó khăn, 1 slide Hướng phát triển giống hệt file mẫu!)*

**Slide 16A — Ưu điểm & Khó khăn:**
- **Ưu điểm:**
  - Đáp ứng trọn vẹn **4 tính chất OOP** + chuẩn bài giảng (Con trỏ lớp cơ sở, Luật Bộ Ba `Rule of Three`, `friend operator<<`, Ngoại lệ kế thừa `std::exception`).
  - Kiến trúc module hóa sạch sẽ (28 file `.h`/`.cpp`), tách biệt lớp quản lý (`FeedbackManager`), lớp tích điểm (`RewardSystem`) và lớp lỗi (`FeedbackException`).
  - Nhiều tính năng thực tế vượt trội: Biểu đồ sao trực quan, Thùng rác Undo, Chống spam/lệch điểm, lưu đọc file và xuất Excel CSV.
- **Khó khăn / Hạn chế:**
  - Quản lý bộ nhớ động thủ công (`new`/`delete`) trên cả 2 danh sách `list_` và `trash_` đòi hỏi phải thiết kế kỹ Luật Bộ Ba và hàm `clone()` để tránh rò rỉ bộ nhớ hoặc *Double Free*.
  - Số lượng file nhiều (28 file) cần quy ước đặt tên và cấu trúc kế thừa chặt chẽ để tránh nhầm lẫn khi bảo trì.
  - Giao diện hiện tại vẫn chạy trên màn hình Console (dòng lệnh) và chưa có xác thực tài khoản người dùng.

**Slide 16B — Hướng phát triển:**
- **Tích hợp CSDL thực tế:** Chuyển từ lưu file `.txt` sang SQLite / MySQL để truy vấn nhanh khi lượng đánh giá lớn (hàng chục nghìn bản ghi).
- **Nâng cấp bảo mật & phân quyền:** Bổ sung đăng nhập phân biệt vai trò *Khách hàng* (chỉ được thêm/sửa đánh giá của mình) và *Quản lý* (duyệt, phản hồi, đóng sự cố, dọn thùng rác).
- **Xây dựng giao diện đồ họa (GUI / Web):** Chuyển đổi từ Console sang giao diện trực quan có biểu đồ màu sắc và lọc tìm kiếm tức thì.
- **Tích hợp liên module khi ghép toàn nhóm:** Liên kết mã đánh giá với mã hóa đơn / mã thành viên thực tế để xác thực "Khách đã mua/thuê thật mới được đánh giá".
