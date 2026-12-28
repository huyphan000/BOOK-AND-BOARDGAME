// ============================================================================
// FeedbackException.h — [Lesson 6 - Slide 10]: Lớp ngoại lệ tự định nghĩa
// Kế thừa từ lớp chuẩn `std::exception` của C++ và viết lại (override) hàm `what()`
// giúp phân biệt rõ từng loại lỗi nghiệp vụ khi kiểm tra dữ liệu đánh giá.
// ============================================================================
#ifndef FEEDBACK_MODULE_FEEDBACK_EXCEPTION_H  // Chống nhúng trùng file .h nhiều lần
#define FEEDBACK_MODULE_FEEDBACK_EXCEPTION_H  // Đánh dấu file này đã được nhúng

#include <exception>  // Nhúng lớp ngoại lệ gốc std::exception của thư viện chuẩn C++
#include <string>     // Nhúng kiểu chuỗi std::string để lưu nội dung thông báo lỗi

// ============================================================================
// Lớp ngoại lệ cha dùng chung cho toàn bộ module Feedback (kế thừa std::exception)
// ============================================================================
class FeedbackException : public std::exception {
private:
    std::string message_;  // Biến private lưu câu thông báo lỗi chi tiết

public:
    // Constructor: nhận câu thông báo lỗi và lưu vào biến message_
    FeedbackException(const std::string& message) : message_(message) {}

    // Destructor ảo: bắt buộc có `noexcept` (không ném lỗi khi hủy) để khớp std::exception
    virtual ~FeedbackException() noexcept {}

    // Ghi đè (override) hàm what() của std::exception -> trả về chuỗi C (const char*)
    // để lệnh `cout << e.what();` bên trong khối `catch` in ra đúng lý do lỗi
    const char* what() const noexcept override {
        return message_.c_str();  // Đổi std::string sang kiểu const char*
    }
};

// ============================================================================
// Ngoại lệ con 1: Báo lỗi dữ liệu bắt buộc bị bỏ trống (ID rỗng, tên rỗng...)
// ============================================================================
class InvalidFeedbackDataException : public FeedbackException {
public:
    // Gọi constructor lớp cha FeedbackException và tự gắn nhãn "[Du lieu khong hop le] " ở đầu
    InvalidFeedbackDataException(const std::string& message)
        : FeedbackException("[Du lieu khong hop le] " + message) {}
};

// ============================================================================
// Ngoại lệ con 2: Báo lỗi số sao ngoài [1..5] hoặc số ngày/số phút bị âm
// ============================================================================
class InvalidRatingException : public FeedbackException {
public:
    // Gọi constructor lớp cha và gắn nhãn "[Gia tri ngoai mien cho phep] " ở đầu
    InvalidRatingException(const std::string& message)
        : FeedbackException("[Gia tri ngoai mien cho phep] " + message) {}
};

// ============================================================================
// Ngoại lệ con 3: Báo lỗi khi thêm 1 đánh giá có mã ID đã tồn tại trong danh sách
// ============================================================================
class DuplicateFeedbackException : public FeedbackException {
public:
    // Nhận mã ID bị trùng và ghép sẵn thành câu thông báo rõ ràng
    DuplicateFeedbackException(const std::string& id)
        : FeedbackException("[Trung ma ID] Ma danh gia '" + id + "' da ton tai trong he thong!") {}
};

#endif  // Kết thúc vùng bảo vệ chống nhúng trùng
