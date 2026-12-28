// ============================================================================
// SupportFeedback.cpp — Cài đặt chi tiết lớp Đánh giá HỖ TRỢ ĐỔI TRẢ TẠI QUẦY
// ============================================================================
#include "SupportFeedback.h"    // Nhúng khai báo lớp Hỗ trợ tại quầy
#include "FeedbackException.h"  // Nhúng ngoại lệ tự định nghĩa

#include <iostream>

using namespace std;

// Constructor: gọi lớp trung gian ServiceFeedback trước, rồi kiểm tra 3 biến riêng
SupportFeedback::SupportFeedback(const FeedbackInfo& info, int staffAttitude,
                                 int waitTimeMinutes, const string& issueCategory,
                                 int fairnessRating, bool resolvedAtCounter)
    : ServiceFeedback(info, staffAttitude, waitTimeMinutes), // Khởi tạo phần chung nhóm Dịch vụ
      issueCategory_(issueCategory),                         // Gán loại vấn đề hỗ trợ
      fairnessRating_(fairnessRating),                       // Gán điểm giải quyết thỏa đáng (1..5)
      resolvedAtCounter_(resolvedAtCounter) {                // Gán cờ đã giải quyết xong tại quầy chưa
    if (issueCategory_.empty()) {                            // Cấm bỏ trống loại sự cố hỗ trợ
        throw InvalidFeedbackDataException("Loai van de ho tro khong duoc de trong!");
    }
    validateRating(fairnessRating_, "Diem muc do giai quyet thoa dang");
}

// [Lesson 5 - Đa hình]: Công thức tính điểm riêng cho Hỗ trợ đổi trả tại quầy
double SupportFeedback::calculateScore() const {
    double score = 0.45 * fairnessRating_ + 0.35 * getStaffAttitude() + 0.20 * getRating();
    if (!resolvedAtCounter_) score -= 0.80;       // Chưa giải quyết xong tại quầy -> trừ 0.8 điểm
    if (getWaitTimeMinutes() > 20) score -= 0.40; // Chờ xử lý lâu hơn 20 phút -> trừ 0.4 điểm
    return clampScore(score);
}

// Đánh giá mức nghiêm trọng: chưa xong tại quầy VÀ mức thỏa đáng <= 2 -> Critical (quản lý xử lý gấp)
SeverityLevel SupportFeedback::evaluateSeverity() const {
    if (!resolvedAtCounter_ && fairnessRating_ <= 2) return SeverityLevel::Critical;
    if (!resolvedAtCounter_ || getStaffAttitude() <= 2 || fairnessRating_ <= 2) return SeverityLevel::High;
    if (getWaitTimeMinutes() > 20 || getRating() <= 2) return SeverityLevel::Low;
    return SeverityLevel::Normal;
}

// Gợi ý hướng xử lý cho quản lý cửa hàng
string SupportFeedback::generateActionPlan() const {
    if (!resolvedAtCounter_) {
        return "Quan ly truc tiep lien he xu ly dut diem khieu nai [" + issueCategory_ + "] trong 24h.";
    }
    if (getStaffAttitude() <= 2) {
        return "Dao tao lai quy tac giao tiep khi xu ly doi tra/khieu nai tai quay.";
    }
    if (fairnessRating_ <= 2) {
        return "Ra soat lai quy dinh doi tra/den bu cho nhom su co [" + issueCategory_ + "].";
    }
    return "Khong can xu ly.";
}

// [Lesson 5 - Đa hình]: Điểm thưởng tích lũy khi khách phản hồi chất lượng hỗ trợ tại quầy
int SupportFeedback::calculateRewardPoints() const {
    int pts = 15;                         // Khuyến khích khách góp ý khâu CSKH -> cơ bản +15đ
    if (!getComment().empty()) pts += 10; // Có góp ý chi tiết -> thưởng thêm +10đ
    return pts;
}

// In dòng thông tin riêng của Hỗ trợ tại quầy
void SupportFeedback::displayDetails() const {
    cout << "Chi tiet Ho tro (" << issueCategory_ << "): Thoa dang=" << fairnessRating_
         << "/5, Thai do NV=" << getStaffAttitude() << "/5, Cho xu ly="
         << getWaitTimeMinutes() << " phut | Xong tai quay: "
         << (resolvedAtCounter_ ? "Co" : "Chua") << "\n";
}

// Đóng gói 5 trường riêng (2 trường của ServiceFeedback + 3 trường của SupportFeedback)
string SupportFeedback::serializeDetails() const {
    return to_string(getStaffAttitude()) + "|" +   // Cột 10: điểm thái độ nhân viên CSKH
           to_string(getWaitTimeMinutes()) + "|" + // Cột 11: số phút chờ xử lý
           escapeField(issueCategory_) + "|" +     // Cột 12: loại vấn đề hỗ trợ
           to_string(fairnessRating_) + "|" +      // Cột 13: điểm mức độ thỏa đáng
           (resolvedAtCounter_ ? "1" : "0");       // Cột 14: đã xong tại quầy chưa (1/0)
}
