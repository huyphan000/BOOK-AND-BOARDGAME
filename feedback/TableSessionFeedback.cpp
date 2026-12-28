// ============================================================================
// TableSessionFeedback.cpp — Cài đặt chi tiết lớp Đánh giá CHƠI TẠI BÀN / CAFE
// ============================================================================
#include "TableSessionFeedback.h"  // Nhúng khai báo lớp Chơi tại bàn
#include "FeedbackException.h"     // Nhúng ngoại lệ tự định nghĩa

#include <iostream>

using namespace std;

// Constructor: truyền gameMasterRating & waitTimeMinutes lên lớp cha ServiceFeedback
TableSessionFeedback::TableSessionFeedback(const FeedbackInfo& info, const string& tableCode,
                                           int gameMasterRating, int ambienceRating, int waitTimeMinutes)
    : ServiceFeedback(info, gameMasterRating, waitTimeMinutes), // Khởi tạo phần chung nhóm Dịch vụ
      tableCode_(tableCode),                                    // Gán mã bàn (VD: "B04")
      ambienceRating_(ambienceRating) {                         // Gán điểm không gian quán (1..5)
    if (tableCode_.empty()) {                                   // Cấm mã bàn bỏ trống
        throw InvalidFeedbackDataException("Ma so ban khong duoc de trong!");
    }
    validateRating(ambienceRating_, "Diem khong gian quan");    // Kiểm tra điểm không gian [1..5]
}

// [Lesson 5 - Đa hình]: Công thức tính điểm riêng (có trừ phạt nếu khách chờ bàn quá lâu)
double TableSessionFeedback::calculateScore() const {
    double score = 0.45 * getGameMasterRating() + 0.35 * ambienceRating_ + 0.20 * getRating();
    if (getWaitTimeMinutes() > 15) score -= 0.40; // Chờ > 15 phút -> trừ 0.4 điểm
    if (getWaitTimeMinutes() > 30) score -= 0.50; // Chờ > 30 phút -> trừ thêm 0.5 điểm nữa
    return clampScore(score);                     // Kẹp điểm luôn nằm trong [1.0, 5.0]
}

// Đánh giá mức nghiêm trọng: Game Master kém (<= 2) hoặc chờ bàn > 30 phút -> mức High
SeverityLevel TableSessionFeedback::evaluateSeverity() const {
    if (getGameMasterRating() <= 2 || getWaitTimeMinutes() > 30) return SeverityLevel::High;
    if (ambienceRating_ <= 2 || getRating() <= 2) return SeverityLevel::Low;
    return SeverityLevel::Normal;
}

// Gợi ý hướng xử lý cho quản lý ca trực tại quán
string TableSessionFeedback::generateActionPlan() const {
    if (getGameMasterRating() <= 2) return "Dao tao lai ky nang huong dan cua nhan vien tai ban " + tableCode_ + ".";
    if (getWaitTimeMinutes() > 30)  return "Bo sung nhan su gio cao diem de giam thoi gian cho ban.";
    if (ambienceRating_ <= 2)       return "Kiem tra anh sang, dieu hoa va do on tai khu vuc ban " + tableCode_ + ".";
    return "Khong can xu ly.";
}

// [Lesson 5 - Đa hình]: Tính điểm thưởng tích lũy khi đánh giá trải nghiệm tại bàn
int TableSessionFeedback::calculateRewardPoints() const {
    int pts = 10;                          // Điểm cơ bản
    if (!getComment().empty()) pts += 5;   // Có bình luận góp ý -> thưởng thêm +5đ
    if (getHelpfulVotes() >= 2) pts += 5;  // Đánh giá được >= 2 người vote hữu ích -> thưởng thêm +5đ
    return pts;
}

// In dòng thông tin riêng của Chơi tại bàn (được Feedback::display() gọi tự động)
void TableSessionFeedback::displayDetails() const {
    cout << "Chi tiet Tai ban (" << tableCode_ << "): GameMaster=" << getGameMasterRating()
         << "/5, Khong gian=" << ambienceRating_ << "/5, Cho ban=" << getWaitTimeMinutes() << " phut\n";
}

// Đóng gói 4 thông số riêng thành chuỗi ngăn cách bởi '|' để lưu xuống file text
string TableSessionFeedback::serializeDetails() const {
    return escapeField(tableCode_) + "|" +         // Cột 10: mã bàn
           to_string(getGameMasterRating()) + "|" +// Cột 11: điểm Game Master
           to_string(ambienceRating_) + "|" +      // Cột 12: điểm không gian quán
           to_string(getWaitTimeMinutes());        // Cột 13: thời gian chờ bàn (phút)
}
