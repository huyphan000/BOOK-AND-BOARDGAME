// ============================================================================
// Feedback.h — Lớp cơ sở trừu tượng (Tầng 0) của toàn bộ hệ thống Đánh giá
// Áp dụng đầy đủ 4 tính chất OOP theo bài giảng thầy Phạm Xuân Hiển:
//  - [Lesson 3 - Đóng gói]: Thuộc tính để private, đọc/sửa qua getter & setter
//  - [Lesson 4 - Kế thừa]: Làm lớp cha cho 2 nhánh đa tầng (Rental & Service) và 8 lớp con
//  - [Lesson 5 - Đa hình]: Hàm ảo (virtual) + hàm thuần ảo (= 0) + destructor ảo (virtual ~)
//  - [Lesson 6 - Trừu tượng & Ngoại lệ]: Tách .h/.cpp, lớp trừu tượng, ném FeedbackException
// ============================================================================
#ifndef FEEDBACK_MODULE_FEEDBACK_H  // Bảo vệ chống include file nhiều lần
#define FEEDBACK_MODULE_FEEDBACK_H

#include <string>    // Dùng std::string cho các chuỗi văn bản

// Liệt kê 4 trạng thái xử lý của một bài đánh giá (dùng enum class để tránh trùng tên)
enum class FeedbackStatus {
    Pending = 0,    // 0: Mới tạo, đang chờ duyệt
    Approved = 1,   // 1: Đã duyệt hiển thị công khai
    Escalated = 2,  // 2: Phát hiện sự cố nghiêm trọng -> gắn cờ xử lý gấp
    Resolved = 3    // 3: Cửa hàng đã giải quyết xong sự cố
};

// Liệt kê 4 mức độ nghiêm trọng của sự cố (sắp tăng dần từ 0 đến 3 để dễ so sánh >=)
enum class SeverityLevel {
    Normal = 0,     // 0: Bình thường, không có sự cố
    Low = 1,        // 1: Mức thấp, cần lưu ý theo dõi
    High = 2,       // 2: Mức cao, cần xử lý sớm
    Critical = 3    // 3: Nghiêm trọng, phải xử lý ngay lập tức
};

// Khai báo 2 hàm tiện ích đổi enum sang chuỗi chữ (cài đặt trong Feedback.cpp)
std::string statusToString(FeedbackStatus status);
std::string severityToString(SeverityLevel level);

// Struct đóng gói 5 thông tin đầu vào chung của mọi đánh giá -> giúp Constructor gọn hơn
struct FeedbackInfo {
    std::string id;            // Mã đánh giá duy nhất (VD: "FB01")
    std::string reviewerName;  // Tên khách hàng gửi đánh giá
    std::string targetName;    // Tên cuốn truyện / bộ Board Game / chi nhánh / quầy dịch vụ
    int rating;                // Số sao tổng quan ban đầu (từ 1 đến 5)
    std::string comment;       // Nội dung bình luận tự do của khách (có thể để trống)
};

// ============================================================================
// LỚP CƠ SỞ TRỪU TƯỢNG: Feedback (không thể tạo trực tiếp đối tượng `Feedback`)
// ============================================================================
class Feedback {
private:
    // [Lesson 3 - Đóng gói]: Giấu kín 9 dữ liệu cốt lõi trong private để bên ngoài
    // không thể tự ý gán sai (VD: rating = 99 hoặc id = ""). Muốn đọc/sửa phải qua hàm public.
    std::string id_;              // Mã đánh giá
    std::string reviewerName_;    // Tên khách hàng
    std::string targetName_;      // Tên sản phẩm / chi nhánh được đánh giá
    int rating_;                  // Số sao gốc (1..5)
    std::string comment_;         // Nội dung bình luận
    FeedbackStatus status_;       // Trạng thái duyệt/xử lý hiện tại
    int helpfulVotes_;            // Số lượt người khác bấm "Hữu ích"
    std::string storeReply_;      // Câu trả lời phản hồi từ cửa hàng
    std::string resolutionNote_;  // Ghi chú kết quả xử lý khi đóng sự cố

protected:
    // [Lesson 4 - Phạm vi protected]: Chỉ lớp cha Feedback và các lớp con kế thừa được gọi.
    // Dùng `static` vì 3 hàm tiện ích này không cần truy cập biến riêng của đối tượng.
    static void validateRating(int value, const std::string& fieldName); // Sai [1..5] -> ném InvalidRatingException
    static double clampScore(double score);                              // Kẹp điểm luôn nằm gọn trong [1.0, 5.0]
    static std::string escapeField(const std::string& input);            // Bảo vệ dấu '|' và '\n' khi ghi file .txt

    // [Lesson 5 & 6]: 3 hàm thuần ảo nội bộ (Template Method) — lớp cha gọi bên trong display()/serialize(),
    // còn từng lớp con tự viết phần in/lưu riêng của mình mà người ngoài không cần gọi trực tiếp.
    virtual void displayDetails() const = 0;                  // Lớp con tự in tiêu chí chi tiết ra màn hình
    virtual std::string getTag() const = 0;                   // Lớp con tự trả về nhãn lưu file (VD: "BG_RENTAL")
    virtual std::string serializeDetails() const = 0;         // Lớp con tự đóng gói biến riêng thành chuỗi

public:
    // [Lesson 3]: Constructor khởi tạo 5 thông tin chung và kiểm tra dữ liệu hợp lệ
    Feedback(const FeedbackInfo& info);

    // [Lesson 5 - Slide 10]: Destructor ảo — BẮT BUỘC phải có `virtual` để khi `delete`
    // qua con trỏ lớp cha `Feedback*`, C++ gọi đúng destructor của lớp con trước rồi mới hủy cha
    virtual ~Feedback() {}

    // [Lesson 3 - Slide 5]: Các hàm get (có `const` cam kết chỉ đọc, không làm thay đổi đối tượng)
    std::string getId() const { return id_; }                          // Lấy mã đánh giá
    std::string getReviewerName() const { return reviewerName_; }      // Lấy tên khách hàng
    std::string getTargetName() const { return targetName_; }          // Lấy tên sản phẩm/chi nhánh
    int getRating() const { return rating_; }                          // Lấy số sao gốc (1..5)
    std::string getComment() const { return comment_; }                // Lấy nội dung bình luận
    FeedbackStatus getStatus() const { return status_; }               // Lấy trạng thái hiện tại
    int getHelpfulVotes() const { return helpfulVotes_; }              // Lấy số lượt vote hữu ích
    std::string getStoreReply() const { return storeReply_; }          // Lấy phản hồi của cửa hàng
    std::string getResolutionNote() const { return resolutionNote_; }  // Lấy ghi chú giải quyết sự cố

    // Các hàm thay đổi trạng thái có kiểm soát (Setter thông minh)
    void approve();                                         // Chuyển trạng thái Pending -> Approved
    void escalate();                                        // Gắn cờ Escalated nếu chưa Resolved
    void markHelpful();                                     // Tăng lượt vote hữu ích thêm +1
    void setComment(const std::string& newComment);         // Cập nhật nội dung bình luận (Update)
    void replyByStore(const std::string& reply);            // Lưu câu phản hồi của cửa hàng (cấm rỗng)
    bool resolve(const std::string& note);                  // Đóng sự cố kèm ghi chú (trả false nếu đã đóng)
    void restoreState(FeedbackStatus status, int helpfulVotes,
                      const std::string& reply, const std::string& note); // Khôi phục trạng thái khi đọc file

    // [Lesson 5 - Slide 11]: 5 hàm thuần ảo (= 0) biến Feedback thành Lớp cơ sở trừu tượng.
    // Bắt buộc MỌI lớp con cụ thể (cả 8 lớp) phải tự cài đặt (override) công thức riêng:
    virtual std::string getType() const = 0;            // 1. Trả về tên tiếng Anh/loại đánh giá
    virtual double calculateScore() const = 0;          // 2. Tính điểm quy đổi theo trọng số riêng
    virtual SeverityLevel evaluateSeverity() const = 0; // 3. Tự đánh giá mức độ nghiêm trọng sự cố
    virtual std::string generateActionPlan() const = 0; // 4. Đề xuất hướng xử lý cho nhân viên
    virtual int calculateRewardPoints() const = 0;      // 5. Tính điểm thưởng tích lũy đổi Voucher

    // [Lesson 3 Slide 13 + Lesson 5]: Hàm nhân bản đa hình (Prototype Pattern)
    // Giúp FeedbackManager sao chép sâu (deep copy) đúng đối tượng lớp con qua con trỏ Feedback*
    virtual Feedback* clone() const = 0;

    // Hàm public bọc gọi getTag() để FeedbackManager lọc danh sách theo loại đánh giá
    std::string getCategoryTag() const { return getTag(); }

    // Hàm xuất thông tin đầy đủ ra màn hình (cout) và đóng gói chuỗi ghi file
    void display() const;
    std::string serialize() const;
};

#endif  // Kết thúc file Feedback.h
