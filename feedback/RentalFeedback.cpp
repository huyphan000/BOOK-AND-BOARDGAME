// ============================================================================
// RentalFeedback.cpp — Cài đặt lớp trung gian Tầng 1 cho nhóm dịch vụ Cho thuê
// ============================================================================
#include "RentalFeedback.h"     // Nhúng khai báo lớp RentalFeedback
#include "FeedbackException.h"  // Nhúng ngoại lệ InvalidRatingException

using namespace std;

// [Lesson 4 - Slide 25]: Gọi constructor lớp cha Feedback(info) bằng danh sách khởi tạo ':'
RentalFeedback::RentalFeedback(const FeedbackInfo& info, int rentalDays, bool durationEnough)
    : Feedback(info),                   // Khởi tạo 9 biến chung ở lớp cha Feedback trước
      rentalDays_(rentalDays),          // Gán số ngày thuê vào biến private
      durationEnough_(durationEnough) { // Gán trạng thái thời lượng thuê đủ/thiếu
    if (rentalDays_ <= 0) {             // Ràng buộc nghiệp vụ: không thể thuê <= 0 ngày
        throw InvalidRatingException("So ngay thue phai lon hon 0!");
    }
}

// Setter cập nhật số ngày thuê có kiểm tra an toàn (chống gán số âm hoặc 0)
void RentalFeedback::setRentalDays(int rentalDays) {
    if (rentalDays <= 0) {
        throw InvalidRatingException("So ngay thue phai lon hon 0!");
    }
    rentalDays_ = rentalDays;  // Hợp lệ mới cho phép ghi đè
}

// Setter cập nhật lại đánh giá thời lượng thuê có đủ không
void RentalFeedback::setDurationEnough(bool durationEnough) {
    durationEnough_ = durationEnough;
}
