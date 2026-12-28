// ============================================================================
// SupportFeedback.h — LỚP CON 8: Đánh giá HỖ TRỢ ĐỔI TRẢ / KHIẾU NẠI TẠI QUẦY
// Kế thừa đa tầng (Tầng 2): Feedback -> ServiceFeedback -> SupportFeedback
// Dùng chung thái độ nhân viên CSKH & thời gian chờ xử lý từ lớp cha ServiceFeedback
// ============================================================================
#ifndef FEEDBACK_MODULE_SUPPORT_FEEDBACK_H
#define FEEDBACK_MODULE_SUPPORT_FEEDBACK_H

#include "ServiceFeedback.h"  // Nhúng lớp cha trung gian ServiceFeedback

#include <string>

class SupportFeedback : public ServiceFeedback {
private:
    // 3 thuộc tính riêng của nghiệp vụ Hỗ trợ đổi trả / khiếu nại tại quầy
    std::string issueCategory_;  // Loại hỗ trợ (VD: "Doi truyen loi", "Bu linh kien", "Gia han")
    int fairnessRating_;         // Điểm mức độ giải quyết công bằng, thỏa đáng (1..5)
    bool resolvedAtCounter_;     // true = xử lý xong ngay tại quầy, false = khách phải chờ hẹn lại

    // 3 hàm nội bộ ghi đè từ lớp cha Feedback
    void displayDetails() const override;
    std::string getTag() const override { return "SUPPORT"; }
    std::string serializeDetails() const override;

public:
    // Constructor: nhận info + 2 biến của ServiceFeedback + 3 biến riêng của Hỗ trợ tại quầy
    SupportFeedback(const FeedbackInfo& info, int staffAttitude, int waitTimeMinutes,
                    const std::string& issueCategory, int fairnessRating, bool resolvedAtCounter);

    // [Lesson 3 - Slide 5]: Các hàm get đọc thuộc tính private an toàn
    std::string getIssueCategory() const { return issueCategory_; } // Lấy loại sự cố cần hỗ trợ
    int getFairnessRating() const { return fairnessRating_; }       // Lấy điểm mức độ thỏa đáng
    bool isResolvedAtCounter() const { return resolvedAtCounter_; } // Kiểm tra đã xử lý xong tại quầy chưa

    // [Lesson 5 - Đa hình]: Cài đặt lại 5 hàm thuần ảo + clone()
    std::string getType() const override { return "Counter Support Feedback (" + issueCategory_ + ")"; }
    double calculateScore() const override;
    SeverityLevel evaluateSeverity() const override;
    std::string generateActionPlan() const override;
    int calculateRewardPoints() const override;
    Feedback* clone() const override { return new SupportFeedback(*this); }
};

#endif
