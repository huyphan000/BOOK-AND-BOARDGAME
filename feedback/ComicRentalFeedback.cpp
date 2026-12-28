// ============================================================================
// ComicRentalFeedback.cpp — Cài đặt chi tiết lớp Đánh giá THUÊ truyện tranh
// ============================================================================
#include "ComicRentalFeedback.h"  // Nhúng khai báo lớp Thuê truyện tranh
#include "FeedbackException.h"    // Nhúng ngoại lệ InvalidFeedbackDataException

#include <iostream>

using namespace std;

// Constructor: gọi lớp cha tầng 1 RentalFeedback trước, sau đó gán & kiểm tra 3 biến riêng
ComicRentalFeedback::ComicRentalFeedback(const FeedbackInfo& info, int rentalDays,
                                         bool durationEnough, int bookCondition,
                                         bool reportedDamage, const string& damageNote)
    : RentalFeedback(info, rentalDays, durationEnough), // Khởi tạo lớp cha RentalFeedback (và Feedback)
      bookCondition_(bookCondition),                    // Gán điểm tình trạng sách thuê (1..5)
      reportedDamage_(reportedDamage),                  // Gán cờ báo sách hỏng (true/false)
      damageNote_(damageNote) {                         // Gán ghi chú mô tả chỗ hỏng
    validateRating(bookCondition_, "Diem tinh trang sach");  // Kiểm tra điểm nằm trong [1..5]
    // Ràng buộc nghiệp vụ: đã báo sách hỏng thì phải có ghi chú chỗ hỏng để nhân viên tìm sửa
    if (reportedDamage_ && damageNote_.empty()) {
        throw InvalidFeedbackDataException("Can mo ta chi tiet tinh trang hong khi bao sach bi hong!");
    }
}

// [Lesson 5 - Đa hình]: Công thức tính điểm riêng cho Thuê truyện (tình trạng sách chiếm 45%)
double ComicRentalFeedback::calculateScore() const {
    double durationScore = isDurationEnough() ? 5.0 : 2.5;  // Đủ thời gian đọc = 5đ, ngắn = 2.5đ
    double score = 0.45 * bookCondition_ + 0.35 * getRating() + 0.20 * durationScore;
    if (reportedDamage_) {
        score -= 0.75;  // Trừ nặng 0.75 điểm nếu cuốn truyện cho thuê bị hư hỏng
    }
    return clampScore(score);  // Kẹp điểm trong [1.0, 5.0]
}

// Đánh giá mức độ nghiêm trọng: sách vừa bị báo hỏng vừa quá nát (<= 1) -> Critical
SeverityLevel ComicRentalFeedback::evaluateSeverity() const {
    if (reportedDamage_ && bookCondition_ <= 1) return SeverityLevel::Critical; // Xử lý ngay lập tức
    if (reportedDamage_) return SeverityLevel::High;                            // Có báo hỏng -> mức High
    if (bookCondition_ <= 2 || getRating() <= 2) return SeverityLevel::Low;     // Sách hơi cũ -> mức Low
    return SeverityLevel::Normal;                                               // Bình thường
}

// Gợi ý hướng xử lý cho nhân viên kho sách thuê
string ComicRentalFeedback::generateActionPlan() const {
    if (reportedDamage_) {
        return "Rut cuon truyen khoi ke thue de sua chua/dan gay (" + damageNote_ + ").";
    }
    if (bookCondition_ <= 2) return "Kiem tra do cu cua sach thue va chuan bi cuon thay the.";
    if (getRating() <= 2)    return "Xem xet lai thoi han cho thue hoac chat luong ke sach.";
    return "Khong can xu ly.";
}

// [Lesson 5 - Đa hình]: Điểm thưởng tích lũy khi đánh giá thuê truyện tranh
int ComicRentalFeedback::calculateRewardPoints() const {
    int pts = 10;                             // Điểm cơ bản
    if (reportedDamage_) pts += 15;           // Báo cáo trung thực sách rách giúp quán sửa kịp -> +15đ
    if (!getComment().empty()) pts += 5;      // Có bình luận góp ý -> +5đ
    return pts;
}

// In chi tiết riêng của Thuê truyện tranh (lấy thêm ngày thuê từ lớp cha RentalFeedback)
void ComicRentalFeedback::displayDetails() const {
    cout << "Chi tiet Thue truyen: Tinh trang=" << bookCondition_ << "/5"
         << ", Thoi gian=" << getRentalDays() << " ngay ("
         << (isDurationEnough() ? "Du doc" : "Hoi ngan") << ")"
         << ", Bao hong=" << (reportedDamage_ ? "Co" : "Khong") << "\n";
    if (reportedDamage_) {                    // Chỉ in dòng ghi chú hỏng nếu khách có báo hỏng
        cout << "Ghi chu hong hoc: " << damageNote_ << "\n";
    }
}

// Đóng gói dữ liệu riêng (gồm 2 biến của RentalFeedback + 3 biến của ComicRentalFeedback)
string ComicRentalFeedback::serializeDetails() const {
    return to_string(getRentalDays()) + "|" +       // Cột 10: số ngày thuê
           (isDurationEnough() ? "1" : "0") + "|" + // Cột 11: thời lượng đủ (1/0)
           to_string(bookCondition_) + "|" +        // Cột 12: điểm tình trạng sách
           (reportedDamage_ ? "1" : "0") + "|" +    // Cột 13: có báo hỏng không (1/0)
           escapeField(damageNote_);                // Cột 14: ghi chú vết hỏng
}
