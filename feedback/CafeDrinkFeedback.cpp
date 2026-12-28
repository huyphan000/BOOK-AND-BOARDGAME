// ============================================================================
// CafeDrinkFeedback.cpp — Cài đặt chi tiết lớp Đánh giá ĐỒ UỐNG & SNACK tại quán
// ============================================================================
#include "CafeDrinkFeedback.h"  // Nhúng khai báo lớp Quầy Cafe
#include "FeedbackException.h"  // Nhúng ngoại lệ tự định nghĩa

#include <iostream>

using namespace std;

// Constructor: gọi lớp trung gian ServiceFeedback trước, rồi kiểm tra 3 biến riêng của Quầy Cafe
CafeDrinkFeedback::CafeDrinkFeedback(const FeedbackInfo& info, int staffAttitude,
                                     int waitTimeMinutes, const string& menuItem,
                                     int tasteRating, int priceValueRating)
    : ServiceFeedback(info, staffAttitude, waitTimeMinutes), // Gọi lớp cha Tầng 1
      menuItem_(menuItem),                                   // Gán tên món nước / snack
      tasteRating_(tasteRating),                             // Gán điểm hương vị (1..5)
      priceValueRating_(priceValueRating) {                  // Gán điểm giá cả hợp lý (1..5)
    if (menuItem_.empty()) {                                 // Cấm bỏ trống tên món
        throw InvalidFeedbackDataException("Ten mon nuoc / snack khong duoc de trong!");
    }
    validateRating(tasteRating_, "Diem huong vi do uong/snack");
    validateRating(priceValueRating_, "Diem gia ca hop ly");
}

// [Lesson 5 - Đa hình]: Công thức tính điểm riêng cho Đồ uống & Snack (hương vị chiếm 45%)
double CafeDrinkFeedback::calculateScore() const {
    double score = 0.45 * tasteRating_ + 0.25 * priceValueRating_ +
                   0.15 * getStaffAttitude() + 0.15 * getRating();
    if (getWaitTimeMinutes() > 15) score -= 0.40; // Chờ ra nước > 15 phút -> trừ 0.4 điểm
    if (getWaitTimeMinutes() > 25) score -= 0.50; // Chờ ra nước > 25 phút -> trừ thêm 0.5 điểm
    return clampScore(score);
}

// Đánh giá mức nghiêm trọng: hương vị <= 1 (nghi ngờ hỏng nguyên liệu / mất vệ sinh) -> Critical
SeverityLevel CafeDrinkFeedback::evaluateSeverity() const {
    if (tasteRating_ <= 1) return SeverityLevel::Critical;
    if (tasteRating_ <= 2 || getStaffAttitude() <= 2 || getWaitTimeMinutes() > 25) return SeverityLevel::High;
    if (priceValueRating_ <= 2 || getRating() <= 2) return SeverityLevel::Low;
    return SeverityLevel::Normal;
}

// Gợi ý hướng xử lý cho quầy pha chế
string CafeDrinkFeedback::generateActionPlan() const {
    if (tasteRating_ <= 1) {
        return "Kiem tra ngay chat luong nguyen lieu va cong thuc pha che mon " + menuItem_ + "!";
    }
    if (getWaitTimeMinutes() > 25) {
        return "Toi uu quy trinh ra mon gio cao diem tai quay Cafe.";
    }
    if (getStaffAttitude() <= 2) {
        return "Nhac nho thai do phuc vu cua nhan vien quay Cafe.";
    }
    if (tasteRating_ <= 2 || priceValueRating_ <= 2) {
        return "Dieu chinh lai cong thuc hoac gia ban cho mon " + menuItem_ + ".";
    }
    return "Khong can xu ly.";
}

// [Lesson 5 - Đa hình]: Điểm thưởng tích lũy khi đánh giá đồ uống tại quán
int CafeDrinkFeedback::calculateRewardPoints() const {
    int pts = 10;                        // Điểm cơ bản
    if (!getComment().empty()) pts += 5; // Có viết bình luận góp ý về món -> +5đ
    return pts;
}

// In dòng thông tin riêng của Đồ uống & Snack
void CafeDrinkFeedback::displayDetails() const {
    cout << "Chi tiet Quay Cafe (" << menuItem_ << "): Huong vi=" << tasteRating_
         << "/5, Gia ca=" << priceValueRating_ << "/5, Phuc vu=" << getStaffAttitude()
         << "/5, Cho mon=" << getWaitTimeMinutes() << " phut\n";
}

// Đóng gói 5 trường riêng (2 trường của ServiceFeedback + 3 trường của CafeDrinkFeedback)
string CafeDrinkFeedback::serializeDetails() const {
    return to_string(getStaffAttitude()) + "|" +   // Cột 10: điểm thái độ pha chế/phục vụ
           to_string(getWaitTimeMinutes()) + "|" + // Cột 11: số phút chờ ra món
           escapeField(menuItem_) + "|" +          // Cột 12: tên món nước/snack
           to_string(tasteRating_) + "|" +         // Cột 13: điểm hương vị
           to_string(priceValueRating_);           // Cột 14: điểm giá cả hợp lý
}
