// ============================================================================
// BuybackFeedback.h — LỚP CON 4: Đánh giá sau khi BÁN LẠI truyện cũ cho cửa hàng
// Kế thừa trực tiếp từ lớp cơ sở trừu tượng Feedback (Tầng 1)
// ============================================================================
#ifndef FEEDBACK_MODULE_BUYBACK_FEEDBACK_H
#define FEEDBACK_MODULE_BUYBACK_FEEDBACK_H

#include "Feedback.h"  // Nhúng lớp cha Feedback

#include <string>

class BuybackFeedback : public Feedback {
private:
    // 4 thuộc tính riêng của nghiệp vụ Thu mua truyện cũ (đóng gói kín trong private)
    std::string itemKind_;  // Loại hàng khách bán lại (VD: "Comic Set", "Truyen le")
    int priceFairness_;     // Điểm mức độ hợp lý của giá thu mua (1..5)
    int staffAttitude_;     // Điểm thái độ nhân viên thẩm định/thu mua (1..5)
    bool wouldSellAgain_;   // true = khách hài lòng và muốn bán lại truyện cũ lần sau

    // 3 hàm nội bộ ghi đè từ lớp cha Feedback
    void displayDetails() const override;
    std::string getTag() const override { return "BUYBACK"; }
    std::string serializeDetails() const override;

public:
    // Constructor: nhận info + 4 thông số riêng của nghiệp vụ Thu mua
    BuybackFeedback(const FeedbackInfo& info, const std::string& itemKind,
                    int priceFairness, int staffAttitude, bool wouldSellAgain);

    // [Lesson 3 - Slide 5]: Các hàm get đọc thuộc tính private an toàn
    std::string getItemKind() const { return itemKind_; }      // Lấy loại hàng bán lại
    int getPriceFairness() const { return priceFairness_; }    // Lấy điểm giá thu mua
    int getStaffAttitude() const { return staffAttitude_; }    // Lấy điểm thái độ nhân viên
    bool wouldSellAgain() const { return wouldSellAgain_; }    // Kiểm tra có muốn bán lại lần sau không

    // [Lesson 5 - Đa hình]: Cài đặt lại 5 hàm thuần ảo + clone()
    std::string getType() const override { return "Buyback Feedback (" + itemKind_ + ")"; }
    double calculateScore() const override;
    SeverityLevel evaluateSeverity() const override;
    std::string generateActionPlan() const override;
    int calculateRewardPoints() const override;
    Feedback* clone() const override { return new BuybackFeedback(*this); }
};

#endif
