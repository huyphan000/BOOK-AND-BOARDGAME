// ============================================================================
// ServiceFeedback.cpp — Cài đặt lớp trung gian Tầng 1 cho nhóm Dịch vụ tại quán
// ============================================================================
#include "ServiceFeedback.h"    // Nhúng khai báo lớp ServiceFeedback
#include "FeedbackException.h"  // Nhúng ngoại lệ InvalidRatingException

using namespace std;

// Constructor: gọi lớp cha Feedback(info) trước, rồi kiểm tra 2 thuộc tính chung của nhóm Dịch vụ
ServiceFeedback::ServiceFeedback(const FeedbackInfo& info, int staffAttitude, int waitTimeMinutes)
    : Feedback(info),                    // Khởi tạo phần chung ở lớp cha Feedback
      staffAttitude_(staffAttitude),     // Gán điểm thái độ nhân viên (1..5)
      waitTimeMinutes_(waitTimeMinutes) {// Gán số phút khách phải chờ (>= 0)
    // Dùng hàm protected validateRating() kế thừa từ lớp cha để kiểm tra [1..5]
    validateRating(staffAttitude_, "Diem thai do nhan vien / nguoi phu trach");
    if (waitTimeMinutes_ < 0) {          // Không cho phép thời gian chờ bị âm
        throw InvalidRatingException("Thoi gian cho tai quan (phut) khong duoc am!");
    }
}

// Cập nhật điểm thái độ nhân viên (kiểm tra nằm trong [1..5] trước khi gán)
void ServiceFeedback::setStaffAttitude(int staffAttitude) {
    validateRating(staffAttitude, "Diem thai do nhan vien / nguoi phu trach");
    staffAttitude_ = staffAttitude;
}

// Cập nhật thời gian chờ tại quán (cấm số âm)
void ServiceFeedback::setWaitTimeMinutes(int waitTimeMinutes) {
    if (waitTimeMinutes < 0) {
        throw InvalidRatingException("Thoi gian cho tai quan (phut) khong duoc am!");
    }
    waitTimeMinutes_ = waitTimeMinutes;
}
