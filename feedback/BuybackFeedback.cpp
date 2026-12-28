// ============================================================================
// BuybackFeedback.cpp — Cài đặt chi tiết lớp Đánh giá THU MUA truyện cũ
// ============================================================================
#include "BuybackFeedback.h"    // Nhúng khai báo lớp Thu mua truyện cũ
#include "FeedbackException.h"  // Nhúng ngoại lệ InvalidFeedbackDataException

#include <iostream>

using namespace std;

// Constructor: gọi lớp cha Feedback(info) trước, sau đó kiểm tra 4 thuộc tính riêng
BuybackFeedback::BuybackFeedback(const FeedbackInfo& info, const string& itemKind,
                                 int priceFairness, int staffAttitude, bool wouldSellAgain)
    : Feedback(info),                  // Khởi tạo 9 biến chung ở lớp cha Feedback
      itemKind_(itemKind),             // Gán loại hàng bán lại (VD: "Comic Set")
      priceFairness_(priceFairness),   // Gán điểm giá thu mua hợp lý (1..5)
      staffAttitude_(staffAttitude),   // Gán điểm thái độ nhân viên định giá (1..5)
      wouldSellAgain_(wouldSellAgain) {// Gán cờ khách có muốn quay lại bán tiếp không
    if (itemKind_.empty()) {           // Cấm bỏ trống loại hàng thu mua
        throw InvalidFeedbackDataException("Loai hang thu mua khong duoc de trong!");
    }
    validateRating(priceFairness_, "Diem gia thu mua hop ly");
    validateRating(staffAttitude_, "Diem thai do nhan vien");
}

// [Lesson 5 - Đa hình]: Công thức tính điểm riêng cho Thu mua (giá thu mua chiếm 50%)
double BuybackFeedback::calculateScore() const {
    double score = 0.50 * priceFairness_ + 0.30 * staffAttitude_ + 0.20 * getRating();
    return clampScore(score);
}

// Đánh giá mức nghiêm trọng: thái độ nhân viên kém (<= 2) -> High
SeverityLevel BuybackFeedback::evaluateSeverity() const {
    if (staffAttitude_ <= 2) return SeverityLevel::High;
    if ((priceFairness_ <= 2 && !wouldSellAgain_) || getRating() <= 2) return SeverityLevel::Low;
    return SeverityLevel::Normal;
}

// Gợi ý hướng xử lý cho quản lý quầy thu mua
string BuybackFeedback::generateActionPlan() const {
    if (staffAttitude_ <= 2) return "Nhac nho thai do nhan vien quay thu mua va xin loi khach hang.";
    if (priceFairness_ <= 2 && !wouldSellAgain_) return "Ra soat lai bang gia thu mua " + itemKind_ + " cu.";
    return "Khong can xu ly.";
}

// [Lesson 5 - Đa hình]: Điểm thưởng tích lũy khi đánh giá thu mua truyện cũ
int BuybackFeedback::calculateRewardPoints() const {
    int pts = 10;                             // Điểm cơ bản
    if (wouldSellAgain_) pts += 10;           // Khách hài lòng muốn tiếp tục bán truyện -> +10đ
    if (!getComment().empty()) pts += 5;      // Có góp ý chi tiết -> +5đ
    return pts;
}

// In chi tiết riêng của Thu mua truyện cũ
void BuybackFeedback::displayDetails() const {
    cout << "Chi tiet Thu mua (" << itemKind_ << "): Gia hop ly=" << priceFairness_
         << "/5, Thai do NV=" << staffAttitude_ << "/5 | Ban lai lan sau: "
         << (wouldSellAgain_ ? "Co" : "Khong") << "\n";
}

// Đóng gói 4 thuộc tính riêng thành chuỗi lưu file
string BuybackFeedback::serializeDetails() const {
    return escapeField(itemKind_) + "|" +    // Cột 10: loại hàng thu mua
           to_string(priceFairness_) + "|" + // Cột 11: điểm giá hợp lý
           to_string(staffAttitude_) + "|" + // Cột 12: điểm thái độ nhân viên
           (wouldSellAgain_ ? "1" : "0");    // Cột 13: có bán lại lần sau không (1/0)
}
