// ============================================================================
// ComicPurchaseFeedback.cpp — Cài đặt chi tiết lớp Đánh giá MUA truyện tranh
// ============================================================================
#include "ComicPurchaseFeedback.h"  // Nhúng khai báo lớp Mua truyện tranh

#include <iostream>

using namespace std;

// Constructor: gọi lớp cha Feedback(info) trước, sau đó khởi tạo 4 thuộc tính riêng
ComicPurchaseFeedback::ComicPurchaseFeedback(const FeedbackInfo& info, int printQuality,
                                             int packaging, int story, bool isCollectorEdition)
    : Feedback(info),                           // Khởi tạo phần dữ liệu chung ở lớp cha
      printQuality_(printQuality),              // Gán điểm chất lượng in (1..5)
      packaging_(packaging),                    // Gán điểm đóng gói (1..5)
      story_(story),                            // Gán điểm nội dung cốt truyện (1..5)
      isCollectorEdition_(isCollectorEdition) { // Gán cờ bản sưu tầm (true/false)
    // Dùng hàm protected validateRating() kế thừa từ lớp cha để kiểm tra cả 3 điểm [1..5]
    validateRating(printQuality_, "Diem chat luong in");
    validateRating(packaging_, "Diem dong goi");
    validateRating(story_, "Diem noi dung truyen");
}

// Trả về tên loại đánh giá (phân biệt rõ giữa bản sưu tầm và bản thường)
string ComicPurchaseFeedback::getType() const {
    return isCollectorEdition_ ? "Comic Purchase (Collector)" : "Comic Purchase Feedback";
}

// [Lesson 5 - Đa hình]: Công thức tính điểm quy đổi riêng cho Mua truyện tranh
double ComicPurchaseFeedback::calculateScore() const {
    double score = 0.0;
    if (isCollectorEdition_) {
        // Bản sưu tầm: khách cực kỳ quan tâm chất lượng in (35%) và đóng gói không móp góc (35%)
        score = 0.35 * printQuality_ + 0.35 * packaging_ + 0.20 * story_ + 0.10 * getRating();
    } else {
        // Bản phổ thông: khách quan tâm nhất đến nội dung cốt truyện (40%)
        score = 0.25 * printQuality_ + 0.20 * packaging_ + 0.40 * story_ + 0.15 * getRating();
    }
    return clampScore(score);  // Kẹp kết quả luôn nằm trong [1.0, 5.0]
}

// Tự đánh giá mức độ nghiêm trọng của sự cố mua truyện
SeverityLevel ComicPurchaseFeedback::evaluateSeverity() const {
    if (isCollectorEdition_ && (printQuality_ <= 2 || packaging_ <= 2)) {
        return SeverityLevel::High;  // Bản sưu tầm mà bị lỗi in hoặc móp góc -> ưu tiên cao (High)
    }
    if (printQuality_ <= 1) return SeverityLevel::High;  // Lỗi in quá nặng (1 sao) -> High
    if (printQuality_ <= 2 || packaging_ <= 2 || getRating() <= 2) {
        return SeverityLevel::Low;   // Điểm thấp nhẹ -> mức Low, cần theo dõi
    }
    return SeverityLevel::Normal;    // Không có sự cố
}

// Gợi ý hướng xử lý cụ thể cho nhân viên bán hàng
string ComicPurchaseFeedback::generateActionPlan() const {
    if (printQuality_ <= 2) return "Lien he doi ban in loi va kiem tra lo truyen hien tai.";
    if (packaging_ <= 2)    return "Nang cap dong goi chong soc va gui voucher xin loi.";
    if (getRating() <= 2)   return "Cham soc khach hang de tim hieu ly do chua hai long.";
    return "Khong can xu ly.";
}

// [Lesson 5 - Đa hình]: Điểm thưởng tích lũy khi đánh giá mua truyện tranh
int ComicPurchaseFeedback::calculateRewardPoints() const {
    int pts = isCollectorEdition_ ? 20 : 10;  // Đánh giá bản sưu tầm thưởng 20đ, bản thường 10đ
    if (!getComment().empty()) pts += 5;      // Có viết bình luận chi tiết -> thưởng thêm +5đ
    return pts;
}

// In dòng thông tin riêng của Mua truyện (được Feedback::display() tự động gọi nhờ đa hình)
void ComicPurchaseFeedback::displayDetails() const {
    cout << "Chi tiet Mua truyen: In=" << printQuality_ << "/5, Dong goi=" << packaging_
         << "/5, Noi dung=" << story_ << "/5 | Phien ban: "
         << (isCollectorEdition_ ? "Suu tam" : "Thuong") << "\n";
}

// Đóng gói 4 thuộc tính riêng thành chuỗi ngăn cách bởi '|' để ghi vào file text
string ComicPurchaseFeedback::serializeDetails() const {
    return to_string(printQuality_) + "|" +         // Cột 10: điểm chất lượng in
           to_string(packaging_) + "|" +            // Cột 11: điểm đóng gói
           to_string(story_) + "|" +                // Cột 12: điểm nội dung
           (isCollectorEdition_ ? "1" : "0");       // Cột 13: 1 = sưu tầm, 0 = thường
}
