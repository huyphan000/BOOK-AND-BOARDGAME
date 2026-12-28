# Cẩm Nang Thuyết Trình & Vấn Đáp Đồ Án OOP — Module `Feedback`

*(Bản lưu trực tiếp trong thư mục `feedback/` — khớp 100% với code và bài giảng thầy Phạm Xuân Hiển, Lesson 1–6)*

## 1. Quy trình chạy từ đầu đến cuối
1. `main()` khởi tạo `FeedbackManager manager;` (danh sách `vector<Feedback*> list_` ban đầu rỗng).
2. Vòng lặp menu `0..10`:
   - **Thêm mới (`1`) / Nạp mẫu (`10`):** Nhập `FeedbackInfo` + tiêu chí riêng -> tạo đối tượng bằng `new <LớpCon>(...)` trong khối `try - catch`. Nếu dữ liệu sai (sao ngoài `1..5`, ngày thuê `<= 0`, trùng ID) sẽ ném `out_of_range` / `invalid_argument` và in `e.what()`.
   - **`manager.addFeedback(fb)`:** Gọi đa hình `fb->evaluateSeverity()` — nếu mức `High`/`Critical` tự gắn cờ `Escalated`, ngược lại `Approved`, rồi lưu con trỏ `Feedback*` vào `list_`.
   - **Hiển thị / Tương tác / Lọc / Xếp hạng (`2..7`):** Gọi đa hình `cout << *list_[i]`, `calculateScore()`, `generateActionPlan()`, `displayTargetRanking()`, `displayTopHelpful()`.
   - **Lưu/Đọc file (`8`) & Xuất Excel (`9`):** Ghi `serialize()` ra `feedback_data.txt`, đọc lại đúng 5 lớp con, hoặc xuất `feedback_report.csv` mở trực tiếp bằng Excel.
   - **Thoát (`0`):** `~FeedbackManager()` tự động chạy vòng lặp `delete list_[i];` -> gọi `virtual ~Feedback()` giải phóng đúng lớp con, không rò rỉ bộ nhớ.

## 2. Kịch bản Demo 2 phút trước giảng viên
- Biên dịch & chạy: `g++ -std=c++11 *.cpp -o feedback_app.exe` rồi `.\feedback_app.exe`
- Bấm `10` (nạp 6 mẫu) -> `2` (xem đa hình 5 loại) -> `5` (sự cố khẩn cấp) -> `6` (bảng xếp hạng & top 3 hữu ích) -> `4` -> `1` -> gõ `catan` -> `9` (xuất Excel CSV) -> `0` (thoát).

## 3. Tóm tắt toàn bộ Biến & Hàm theo từng Class
- **`Feedback` (Lớp cơ sở trừu tượng):**
  - `private`: `id_`, `reviewerName_`, `targetName_`, `rating_`, `comment_`, `status_`, `helpfulVotes_`, `storeReply_`, `resolutionNote_`
  - `protected`: `validateRating()`, `clampScore()`, `escapeField()`, `displayDetails(os) = 0`, `getTag() = 0`, `serializeDetails() = 0`
  - `public`: `Feedback(info)`, `virtual ~Feedback()`, getters, `approve()`, `escalate()`, `markHelpful()`, `setComment()`, `replyByStore()`, `resolve()`, `display()`, `serialize()`, `friend operator<<`, và 5 hàm thuần ảo `getType()`, `calculateScore()`, `evaluateSeverity()`, `generateActionPlan()`, `clone()`.
- **`RentalFeedback` (Lớp trung gian cấp 2):** `private` `rentalDays_`, `durationEnough_` + getters/setters.
- **5 lớp con (đều có đủ getters & `clone()`):**
  1. `ComicPurchaseFeedback`: `printQuality_`, `packaging_`, `story_`, `isCollectorEdition_`
  2. `ComicRentalFeedback` (kế thừa `RentalFeedback`): `bookCondition_`, `reportedDamage_`, `damageNote_`
  3. `BoardGameRentalFeedback` (kế thừa `RentalFeedback`): `completeness_`, `rulebookClarity_`, `missingPieces_`
  4. `BuybackFeedback`: `itemKind_`, `priceFairness_`, `staffAttitude_`, `wouldSellAgain_`
  5. `TableSessionFeedback`: `tableCode_`, `gameMasterRating_`, `ambienceRating_`, `waitTimeMinutes_`
- **`FeedbackManager`:** `private` `vector<Feedback*> list_`; đủ Luật Bộ Ba (Copy Constructor, `operator=`, `~FeedbackManager()`), CRUD (`addFeedback`, `findById`, `removeFeedback`, `resolveFeedback`), Lọc (`displayByTarget`, `displayByTag`, `displayLowRated`), Thống kê (`displayTargetRanking`, `displayTopHelpful`, `displaySummaryReport`), File/CSV (`saveToFile`, `loadFromFile`, `exportToCSV`).

## 4. Giải thích lý do dùng `private`, `protected`, Trừu tượng, Đa hình
- **`private`:** Đặt cho 100% biến dữ liệu (chống gán sai làm hỏng ràng buộc `[1..5]`, `> 0`) và 3 hàm override nội bộ ở 5 lớp lá (tránh bên ngoài gọi nhầm `displayDetails()` thiếu khung).
- **`protected`:** Chỉ đặt ở lớp cha `Feedback` cho 3 hàm tiện ích (`validateRating`, `clampScore`, `escapeField`) và 3 hook Template Method — lớp con cần dùng lại nhưng bên ngoài không được gọi.
- **Trừu tượng (đủ 3 cấp độ Lesson 6 Slide 3):** Cấp 1 (`private/public`), Cấp 2 (Lớp trừu tượng `Feedback` với `= 0` cấm tạo đánh giá chung chung & ép lớp con cài đủ hợp đồng), Cấp 3 (Tách 8 cặp file `.h` và `.cpp`).
- **Đa hình (Lesson 5):** `FeedbackManager` lưu `vector<Feedback*>` và gọi `calculateScore()`, `evaluateSeverity()`, `generateActionPlan()`, `clone()`, `displayDetails()` — 1 dòng gọi chạy ra 5 hành vi khác nhau, không phải viết `switch-case` vùng chọn kiểu.
