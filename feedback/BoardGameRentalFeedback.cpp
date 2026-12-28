// ============================================================================
// BoardGameRentalFeedback.cpp — Cài đặt chi tiết lớp Đánh giá THUÊ Board Game
// ============================================================================
#include "BoardGameRentalFeedback.h"  // Nhúng khai báo lớp Thuê Board Game

#include <iostream>

using namespace std;

// Constructor: gọi lớp cha RentalFeedback trước, sau đó kiểm tra 3 thuộc tính riêng
BoardGameRentalFeedback::BoardGameRentalFeedback(const FeedbackInfo& info, int rentalDays,
                                                 bool durationEnough, int completeness,
                                                 int rulebookClarity, const string& missingPieces)
    : RentalFeedback(info, rentalDays, durationEnough), // Khởi tạo lớp cha tầng 1 RentalFeedback
      completeness_(completeness),                      // Gán điểm độ đầy đủ linh kiện (1..5)
      rulebookClarity_(rulebookClarity),                // Gán điểm luật chơi dễ hiểu (1..5)
      missingPieces_(missingPieces) {                   // Gán tên linh kiện thiếu (rỗng = đủ)
    validateRating(completeness_, "Diem do day du linh kien");
    validateRating(rulebookClarity_, "Diem luat choi de hieu");
    // Ràng buộc logic thông minh: nếu khách đã báo thiếu linh kiện thì điểm đầy đủ không thể là 5/5 -> tự hạ còn 4
    if (!missingPieces_.empty() && completeness_ == 5) {
        completeness_ = 4;
    }
}

// [Lesson 5 - Đa hình]: Công thức tính điểm riêng cho Thuê Board Game (đầy đủ linh kiện chiếm 45%)
double BoardGameRentalFeedback::calculateScore() const {
    double durationScore = isDurationEnough() ? 5.0 : 2.5;
    double score = 0.45 * completeness_ + 0.25 * rulebookClarity_ +
                   0.15 * durationScore + 0.15 * getRating();
    if (!missingPieces_.empty()) {
        score -= 1.0;  // Thiếu quân cờ/xúc xắc làm hỏng trải nghiệm chơi -> phạt nặng -1.0 điểm
    }
    return clampScore(score);
}

// Đánh giá mức nghiêm trọng: thiếu linh kiện -> Critical (phải cách ly hộp game ngay)
SeverityLevel BoardGameRentalFeedback::evaluateSeverity() const {
    if (!missingPieces_.empty()) return SeverityLevel::Critical;              // Thiếu linh kiện -> Critical
    if (completeness_ <= 2) return SeverityLevel::High;                       // Độ đầy đủ quá thấp -> High
    if (rulebookClarity_ <= 2 || getRating() <= 2) return SeverityLevel::Low; // Luật khó hiểu -> Low
    return SeverityLevel::Normal;
}

// Gợi ý hướng xử lý cho nhân viên kiểm kê hộp Board Game
string BoardGameRentalFeedback::generateActionPlan() const {
    if (!missingPieces_.empty()) {
        return "Cach ly hop board game va bo sung linh kien thieu: [" + missingPieces_ + "].";
    }
    if (completeness_ <= 2)    return "Kiem ke lai toan bo quan co/la bai trong hop truoc khi cho thue tiep.";
    if (rulebookClarity_ <= 2) return "In them to tom tat luat choi tieng Viet dat vao trong hop.";
    return "Khong can xu ly.";
}

// [Lesson 5 - Đa hình]: Điểm thưởng tích lũy khi đánh giá thuê Board Game
int BoardGameRentalFeedback::calculateRewardPoints() const {
    int pts = 15;                             // Kiểm kê hộp Board Game tỉ mỉ -> thưởng cơ bản +15đ
    if (!missingPieces_.empty()) pts += 15;   // Báo rõ linh kiện thiếu giúp quán bổ sung kịp -> +15đ
    if (!getComment().empty()) pts += 5;      // Có nhận xét chi tiết -> +5đ
    return pts;
}

// In chi tiết riêng của Thuê Board Game
void BoardGameRentalFeedback::displayDetails() const {
    cout << "Chi tiet Thue Board Game: Day du=" << completeness_ << "/5"
         << ", Luat choi=" << rulebookClarity_ << "/5"
         << ", Thoi gian=" << getRentalDays() << " ngay ("
         << (isDurationEnough() ? "Du choi" : "Hoi ngan") << ")\n";
    if (!missingPieces_.empty()) {            // Chỉ in dòng thiếu linh kiện nếu có báo thiếu
        cout << "Linh kien bi thieu: " << missingPieces_ << "\n";
    }
}

// Đóng gói 5 trường riêng (2 trường của RentalFeedback + 3 trường của BoardGameRentalFeedback)
string BoardGameRentalFeedback::serializeDetails() const {
    return to_string(getRentalDays()) + "|" +       // Cột 10: số ngày thuê
           (isDurationEnough() ? "1" : "0") + "|" + // Cột 11: thời lượng đủ (1/0)
           to_string(completeness_) + "|" +         // Cột 12: điểm độ đầy đủ linh kiện
           to_string(rulebookClarity_) + "|" +      // Cột 13: điểm luật chơi dễ hiểu
           escapeField(missingPieces_);             // Cột 14: mô tả linh kiện bị thiếu
}
