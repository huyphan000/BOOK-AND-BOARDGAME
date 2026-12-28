// ============================================================================
// CafeDrinkFeedback.h — LỚP CON 7: Đánh giá ĐỒ UỐNG & SNACK tại quầy Cafe quán
// Kế thừa đa tầng (Tầng 2): Feedback -> ServiceFeedback -> CafeDrinkFeedback
// Dùng chung thái độ pha chế/phục vụ & thời gian chờ ra món từ lớp cha ServiceFeedback
// ============================================================================
#ifndef FEEDBACK_MODULE_CAFE_DRINK_FEEDBACK_H
#define FEEDBACK_MODULE_CAFE_DRINK_FEEDBACK_H

#include "ServiceFeedback.h"  // Nhúng lớp cha trung gian ServiceFeedback

#include <string>

class CafeDrinkFeedback : public ServiceFeedback {
private:
    // 3 thuộc tính riêng của quầy Cafe & Snack đọc truyện
    std::string menuItem_;  // Tên món nước hoặc đồ ăn nhẹ (VD: "Tra dao cam sa")
    int tasteRating_;       // Điểm đánh giá hương vị, chất lượng món (1..5)
    int priceValueRating_;  // Điểm mức độ hợp lý của giá cả (1..5)

    // 3 hàm nội bộ ghi đè từ lớp cha Feedback
    void displayDetails() const override;
    std::string getTag() const override { return "CAFE_DRINK"; }
    std::string serializeDetails() const override;

public:
    // Constructor: nhận info + 2 biến của ServiceFeedback + 3 biến riêng của quầy Cafe
    CafeDrinkFeedback(const FeedbackInfo& info, int staffAttitude, int waitTimeMinutes,
                      const std::string& menuItem, int tasteRating, int priceValueRating);

    // [Lesson 3 - Slide 5]: Các hàm get đọc thuộc tính private an toàn
    std::string getMenuItem() const { return menuItem_; }         // Lấy tên món nước/snack
    int getTasteRating() const { return tasteRating_; }           // Lấy điểm hương vị
    int getPriceValueRating() const { return priceValueRating_; } // Lấy điểm giá cả hợp lý

    // [Lesson 5 - Đa hình]: Cài đặt lại 5 hàm thuần ảo + clone()
    std::string getType() const override { return "Cafe & Snack Feedback (" + menuItem_ + ")"; }
    double calculateScore() const override;
    SeverityLevel evaluateSeverity() const override;
    std::string generateActionPlan() const override;
    int calculateRewardPoints() const override;
    Feedback* clone() const override { return new CafeDrinkFeedback(*this); }
};

#endif
