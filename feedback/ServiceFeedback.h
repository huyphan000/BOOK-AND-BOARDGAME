// ============================================================================
// ServiceFeedback.h — [Lesson 4 - Kế thừa đa tầng]: Lớp trung gian Tầng 1 (Nhánh 2)
// Song song với RentalFeedback, gom 2 thuộc tính chung cho 4 dịch vụ TẠI CỬA HÀNG:
//   - TableSessionFeedback (Chơi Board Game / đọc truyện tại bàn)
//   - MembershipFeedback   (Gói Hội viên / Thẻ thành viên quán)
//   - CafeDrinkFeedback    (Đồ uống & Snack tại quầy Cafe đọc truyện)
//   - SupportFeedback      (Hỗ trợ đổi trả / xử lý khiếu nại tại quầy)
// ============================================================================
#ifndef FEEDBACK_MODULE_SERVICE_FEEDBACK_H
#define FEEDBACK_MODULE_SERVICE_FEEDBACK_H

#include "Feedback.h"  // Nhúng lớp cha Feedback

class ServiceFeedback : public Feedback {
private:
    int staffAttitude_;    // Điểm thái độ nhân viên / Game Master / Pha chế / CSKH (1..5)
    int waitTimeMinutes_;  // Thời gian khách phải chờ tại quán tính bằng phút (>= 0)

public:
    // Constructor: nhận thông tin chung + điểm nhân viên + số phút chờ
    ServiceFeedback(const FeedbackInfo& info, int staffAttitude, int waitTimeMinutes);

    // [Lesson 3 - Slide 5]: Các hàm get đọc thuộc tính private an toàn
    int getStaffAttitude() const { return staffAttitude_; }      // Lấy điểm thái độ nhân viên
    int getWaitTimeMinutes() const { return waitTimeMinutes_; }  // Lấy thời gian chờ (phút)

    // Các hàm set có kiểm tra ngoại lệ (điểm phải 1..5, phút chờ phải >= 0)
    void setStaffAttitude(int staffAttitude);
    void setWaitTimeMinutes(int waitTimeMinutes);
};

#endif
