// ============================================================================
// ComicRentalFeedback.h — LỚP CON 2: Đánh giá sau khi THUÊ truyện tranh
// Kế thừa đa tầng (Tầng 2): Feedback -> RentalFeedback -> ComicRentalFeedback
// ============================================================================
#ifndef FEEDBACK_MODULE_COMIC_RENTAL_FEEDBACK_H
#define FEEDBACK_MODULE_COMIC_RENTAL_FEEDBACK_H

#include "RentalFeedback.h"  // Nhúng lớp cha trung gian RentalFeedback (có sẵn rentalDays_ & durationEnough_)

#include <string>

class ComicRentalFeedback : public RentalFeedback {
private:
    // 3 thuộc tính riêng chỉ có ở nghiệp vụ Thuê truyện tranh (đóng gói trong private)
    int bookCondition_;      // Điểm độ mới, sạch đẹp của cuốn sách thuê (1..5)
    bool reportedDamage_;    // true = khách báo phát hiện sách bị rách/bung gáy/ố bẩn
    std::string damageNote_; // Ghi chú vị trí rách/hỏng (bắt buộc nhập nếu reportedDamage_ == true)

    // 3 hàm nội bộ ghi đè từ lớp cha Feedback
    void displayDetails() const override;
    std::string getTag() const override { return "COMIC_RENTAL"; }
    std::string serializeDetails() const override;

public:
    // Constructor: nhận info + 2 tham số của RentalFeedback + 3 tham số riêng của Thuê truyện
    ComicRentalFeedback(const FeedbackInfo& info, int rentalDays, bool durationEnough,
                        int bookCondition, bool reportedDamage,
                        const std::string& damageNote = "");

    // [Lesson 3 - Slide 5]: Các hàm get đọc thuộc tính private an toàn
    int getBookCondition() const { return bookCondition_; }    // Lấy điểm tình trạng sách
    bool hasReportedDamage() const { return reportedDamage_; } // Kiểm tra có báo hỏng không
    std::string getDamageNote() const { return damageNote_; }  // Lấy mô tả chi tiết vết hỏng

    // [Lesson 5 - Đa hình]: Cài đặt lại 5 hàm thuần ảo + clone()
    std::string getType() const override { return "Comic Rental Feedback"; }
    double calculateScore() const override;
    SeverityLevel evaluateSeverity() const override;
    std::string generateActionPlan() const override;
    int calculateRewardPoints() const override;
    Feedback* clone() const override { return new ComicRentalFeedback(*this); }
};

#endif
