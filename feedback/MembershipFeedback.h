// ============================================================================
// MembershipFeedback.h — LỚP CON 6: Đánh giá GÓI HỘI VIÊN / THẺ THÀNH VIÊN quán
// Kế thừa đa tầng (Tầng 2): Feedback -> ServiceFeedback -> MembershipFeedback
// Dùng chung thái độ nhân viên làm thẻ & phút chờ kích hoạt từ lớp cha ServiceFeedback
// ============================================================================
#ifndef FEEDBACK_MODULE_MEMBERSHIP_FEEDBACK_H
#define FEEDBACK_MODULE_MEMBERSHIP_FEEDBACK_H

#include "ServiceFeedback.h"  // Nhúng lớp cha trung gian ServiceFeedback

#include <string>

class MembershipFeedback : public ServiceFeedback {
private:
    // 3 thuộc tính riêng của gói Hội viên tại quán
    std::string tierName_;  // Hạng thẻ hội viên (VD: "Thang", "Quy", "VIP")
    int benefitRating_;     // Điểm hài lòng về quyền lợi ưu đãi / miễn tiền cọc (1..5)
    bool wouldRenew_;       // true = khách muốn gia hạn thẻ kỳ sau, false = không gia hạn

    // 3 hàm nội bộ ghi đè từ lớp cha Feedback
    void displayDetails() const override;
    std::string getTag() const override { return "MEMBERSHIP"; }
    std::string serializeDetails() const override;

public:
    // Constructor: nhận info + 2 biến của ServiceFeedback + 3 biến riêng của Hội viên
    MembershipFeedback(const FeedbackInfo& info, int staffAttitude, int waitTimeMinutes,
                       const std::string& tierName, int benefitRating, bool wouldRenew);

    // [Lesson 3 - Slide 5]: Các hàm get đọc thuộc tính private an toàn
    std::string getTierName() const { return tierName_; }    // Lấy tên hạng thẻ
    int getBenefitRating() const { return benefitRating_; }  // Lấy điểm hài lòng quyền lợi
    bool wouldRenew() const { return wouldRenew_; }          // Kiểm tra có muốn gia hạn không

    // [Lesson 5 - Đa hình]: Cài đặt lại 5 hàm thuần ảo + clone()
    std::string getType() const override { return "Membership Feedback (" + tierName_ + ")"; }
    double calculateScore() const override;
    SeverityLevel evaluateSeverity() const override;
    std::string generateActionPlan() const override;
    int calculateRewardPoints() const override;
    Feedback* clone() const override { return new MembershipFeedback(*this); }
};

#endif
