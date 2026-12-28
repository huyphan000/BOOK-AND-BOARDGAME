// ============================================================================
// ComicPurchaseFeedback.h — LỚP CON 1: Đánh giá sau khi MUA truyện tranh
// Kế thừa trực tiếp từ lớp cơ sở trừu tượng Feedback (Tầng 1)
// ============================================================================
#ifndef FEEDBACK_MODULE_COMIC_PURCHASE_FEEDBACK_H
#define FEEDBACK_MODULE_COMIC_PURCHASE_FEEDBACK_H

#include "Feedback.h"  // Nhúng lớp cha Feedback

#include <string>      // Dùng std::string

class ComicPurchaseFeedback : public Feedback {
private:
    // 4 thuộc tính riêng chỉ có ở nghiệp vụ Mua truyện tranh (đóng gói kín trong private)
    int printQuality_;         // Điểm chất lượng giấy, mực in sắc nét (1..5)
    int packaging_;            // Điểm đóng gói chống móp góc truyện (1..5)
    int story_;                // Điểm nội dung cốt truyện hay/dở (1..5)
    bool isCollectorEdition_;  // true = bản sưu tầm giới hạn, false = bản phổ thông

    // 3 hàm nội bộ ghi đè (override) các hàm thuần ảo protected của lớp cha Feedback
    void displayDetails() const override;          // In dòng tiêu chí riêng của Mua truyện
    std::string getTag() const override { return "COMIC_PURCHASE"; } // Nhãn nhận diện khi lưu/đọc file .txt
    std::string serializeDetails() const override;                 // Đóng gói 4 biến riêng thành chuỗi lưu file

public:
    // Constructor: nhận 5 thông tin chung (info) + 4 thông số riêng của Mua truyện
    ComicPurchaseFeedback(const FeedbackInfo& info, int printQuality,
                          int packaging, int story, bool isCollectorEdition);

    // [Lesson 3 - Slide 5]: Các hàm get đọc thuộc tính private an toàn (chỉ đọc, có const)
    int getPrintQuality() const { return printQuality_; }          // Lấy điểm chất lượng in
    int getPackaging() const { return packaging_; }                // Lấy điểm đóng gói
    int getStory() const { return story_; }                        // Lấy điểm nội dung cốt truyện
    bool isCollectorEdition() const { return isCollectorEdition_; } // Kiểm tra có phải bản sưu tầm không

    // [Lesson 5 - Đa hình]: Cài đặt lại (override) 5 hàm thuần ảo public của lớp cha Feedback
    std::string getType() const override;                // Trả về tên loại đánh giá (Bản sưu tầm / Thường)
    double calculateScore() const override;              // Tính điểm quy đổi theo trọng số riêng
    SeverityLevel evaluateSeverity() const override;     // Tự đánh giá mức độ nghiêm trọng sự cố
    std::string generateActionPlan() const override;     // Đề xuất hướng xử lý cho nhân viên
    int calculateRewardPoints() const override;          // Tính điểm thưởng đổi Voucher (20đ sưu tầm / 10đ thường)

    // Nhân bản sâu (deep copy) đúng đối tượng ComicPurchaseFeedback khi sao chép FeedbackManager
    Feedback* clone() const override { return new ComicPurchaseFeedback(*this); }
};

#endif
