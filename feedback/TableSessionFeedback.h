// ============================================================================
// TableSessionFeedback.h — LỚP CON 5: Đánh giá chơi tại bàn / Cafe đọc truyện
// Kế thừa đa tầng (Tầng 2): Feedback -> ServiceFeedback -> TableSessionFeedback
// Tái sử dụng sẵn `staffAttitude_` (điểm Game Master) và `waitTimeMinutes_` (phút chờ bàn)!
// ============================================================================
#ifndef FEEDBACK_MODULE_TABLE_SESSION_FEEDBACK_H
#define FEEDBACK_MODULE_TABLE_SESSION_FEEDBACK_H

#include "ServiceFeedback.h"  // Nhúng lớp cha trung gian ServiceFeedback

#include <string>

class TableSessionFeedback : public ServiceFeedback {
private:
    // 2 thuộc tính riêng chỉ có ở trải nghiệm Chơi tại bàn
    std::string tableCode_;  // Mã số bàn khách ngồi (VD: "B04", "VIP01")
    int ambienceRating_;     // Điểm không gian quán, ánh sáng, máy lạnh, độ ồn (1..5)

    // 3 hàm nội bộ ghi đè từ lớp cha Feedback
    void displayDetails() const override;
    std::string getTag() const override { return "TABLE_SESSION"; }
    std::string serializeDetails() const override;

public:
    // Constructor: nhận info + mã bàn + điểm Game Master + điểm không gian + phút chờ bàn
    TableSessionFeedback(const FeedbackInfo& info, const std::string& tableCode,
                         int gameMasterRating, int ambienceRating, int waitTimeMinutes);

    // [Lesson 3 - Slide 5]: Các hàm get đọc thuộc tính private an toàn
    std::string getTableCode() const { return tableCode_; }          // Lấy mã số bàn
    int getGameMasterRating() const { return getStaffAttitude(); }   // Lấy điểm Game Master từ lớp cha ServiceFeedback
    int getAmbienceRating() const { return ambienceRating_; }        // Lấy điểm không gian quán

    // [Lesson 5 - Đa hình]: Cài đặt lại 5 hàm thuần ảo + clone()
    std::string getType() const override { return "Table Session Feedback"; }
    double calculateScore() const override;
    SeverityLevel evaluateSeverity() const override;
    std::string generateActionPlan() const override;
    int calculateRewardPoints() const override;
    Feedback* clone() const override { return new TableSessionFeedback(*this); }
};

#endif
