// ============================================================================
// MembershipFeedback.cpp — Cài đặt chi tiết lớp Đánh giá GÓI HỘI VIÊN tại quán
// ============================================================================
#include "MembershipFeedback.h"  // Nhúng khai báo lớp Hội viên
#include "FeedbackException.h"   // Nhúng ngoại lệ tự định nghĩa

#include <iostream>

using namespace std;

// Constructor: gọi lớp trung gian ServiceFeedback trước, rồi kiểm tra 3 thuộc tính riêng
MembershipFeedback::MembershipFeedback(const FeedbackInfo& info, int staffAttitude,
                                       int waitTimeMinutes, const string& tierName,
                                       int benefitRating, bool wouldRenew)
    : ServiceFeedback(info, staffAttitude, waitTimeMinutes), // Gọi constructor lớp cha Tầng 1
      tierName_(tierName),                                   // Gán hạng thẻ (VD: "VIP")
      benefitRating_(benefitRating),                         // Gán điểm quyền lợi ưu đãi (1..5)
      wouldRenew_(wouldRenew) {                              // Gán cờ gia hạn kỳ sau
    if (tierName_.empty()) {                                 // Cấm bỏ trống tên hạng thẻ
        throw InvalidFeedbackDataException("Ten hang the hoi vien khong duoc de trong!");
    }
    validateRating(benefitRating_, "Diem hai long quyen loi hoi vien");
}

// [Lesson 5 - Đa hình]: Công thức tính điểm riêng cho Gói Hội viên (quyền lợi chiếm 45%)
double MembershipFeedback::calculateScore() const {
    double score = 0.45 * benefitRating_ + 0.35 * getStaffAttitude() + 0.20 * getRating();
    if (!wouldRenew_) score -= 0.70;              // Không muốn gia hạn nữa -> trừ 0.7 điểm
    if (getWaitTimeMinutes() > 15) score -= 0.30; // Chờ làm/kích hoạt thẻ > 15 phút -> trừ 0.3 điểm
    return clampScore(score);
}

// Đánh giá mức nghiêm trọng: hội viên VIP không gia hạn hoặc thái độ NV kém -> mức High
SeverityLevel MembershipFeedback::evaluateSeverity() const {
    if (!wouldRenew_ && (tierName_ == "VIP" || benefitRating_ <= 2)) return SeverityLevel::High;
    if (getStaffAttitude() <= 2) return SeverityLevel::High;
    if (!wouldRenew_ || benefitRating_ <= 2 || getRating() <= 2) return SeverityLevel::Low;
    return SeverityLevel::Normal;
}

// Gợi ý hướng xử lý cho quản lý giữ chân khách hàng hội viên
string MembershipFeedback::generateActionPlan() const {
    if (!wouldRenew_ && tierName_ == "VIP") {
        return "Lien he cham soc rieng hoi vien VIP va tang uu dai gia han goi.";
    }
    if (getStaffAttitude() <= 2) {
        return "Chan chinh quy trinh tu van va thai do nhan vien quay dang ky hoi vien.";
    }
    if (benefitRating_ <= 2 || !wouldRenew_) {
        return "Ra soat lai chinh sach uu dai/mien coc cho goi hoi vien " + tierName_ + ".";
    }
    return "Khong can xu ly.";
}

// [Lesson 5 - Đa hình]: Điểm thưởng tích lũy khi đánh giá gói hội viên
int MembershipFeedback::calculateRewardPoints() const {
    int pts = (tierName_ == "VIP") ? 20 : 12;  // Hội viên VIP góp ý thưởng 20đ, gói thường 12đ
    if (wouldRenew_) pts += 5;                 // Khách tiếp tục gia hạn -> thưởng thêm +5đ
    if (!getComment().empty()) pts += 5;       // Có bình luận đóng góp -> thưởng thêm +5đ
    return pts;
}

// In dòng thông tin riêng của Gói Hội viên
void MembershipFeedback::displayDetails() const {
    cout << "Chi tiet Hoi vien (Goi " << tierName_ << "): Quyen loi=" << benefitRating_
         << "/5, Thai do NV=" << getStaffAttitude() << "/5, Cho lam the="
         << getWaitTimeMinutes() << " phut | Gia han tiep: "
         << (wouldRenew_ ? "Co" : "Khong") << "\n";
}

// Đóng gói 5 trường riêng (2 trường của ServiceFeedback + 3 trường của MembershipFeedback)
string MembershipFeedback::serializeDetails() const {
    return to_string(getStaffAttitude()) + "|" +   // Cột 10: điểm thái độ nhân viên
           to_string(getWaitTimeMinutes()) + "|" + // Cột 11: phút chờ làm thẻ
           escapeField(tierName_) + "|" +          // Cột 12: tên hạng thẻ
           to_string(benefitRating_) + "|" +       // Cột 13: điểm quyền lợi
           (wouldRenew_ ? "1" : "0");              // Cột 14: có gia hạn không (1/0)
}
