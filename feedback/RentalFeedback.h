// ============================================================================
// RentalFeedback.h — [Lesson 4 - Kế thừa đa tầng]: Lớp trung gian Tầng 1 (Nhánh 1)
// Gom 2 thuộc tính chung của mọi dịch vụ CHO THUÊ (Thuê truyện tranh & Thuê Board Game)
// để tránh lặp lại code ở 2 lớp con. Vẫn là lớp trừu tượng vì chưa cài 5 hàm thuần ảo của cha.
// ============================================================================
#ifndef FEEDBACK_MODULE_RENTAL_FEEDBACK_H
#define FEEDBACK_MODULE_RENTAL_FEEDBACK_H

#include "Feedback.h"  // Nhúng lớp cha Feedback

class RentalFeedback : public Feedback {
private:
    int rentalDays_;       // Số ngày khách thuê (bắt buộc > 0)
    bool durationEnough_;  // Thời hạn thuê có đủ để đọc hết truyện / chơi xong game không?

public:
    // Constructor: nhận thông tin chung + số ngày thuê + đánh giá thời lượng thuê
    RentalFeedback(const FeedbackInfo& info, int rentalDays, bool durationEnough);

    // [Lesson 3 - Slide 5]: Các hàm get chỉ đọc dữ liệu private an toàn
    int getRentalDays() const { return rentalDays_; }          // Lấy số ngày thuê
    bool isDurationEnough() const { return durationEnough_; }  // Kiểm tra thời hạn thuê có đủ không

    // Các hàm set có kiểm tra ràng buộc (ném InvalidRatingException nếu rentalDays <= 0)
    void setRentalDays(int rentalDays);
    void setDurationEnough(bool durationEnough);
};

#endif
