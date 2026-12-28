// ============================================================================
// Feedback.cpp — Cài đặt chi tiết từng hàm cho lớp cơ sở trừu tượng Feedback
// ============================================================================
#include "Feedback.h"           // Nhúng file khai báo lớp Feedback
#include "FeedbackException.h"  // Nhúng các lớp ngoại lệ tự định nghĩa kế thừa std::exception

#include <iomanip>   // Dùng fixed, setprecision(2) để làm tròn điểm 2 chữ số thập phân
#include <iostream>  // Dùng cout, ostream để xuất dữ liệu

using namespace std;  // Chỉ mở `using namespace std;` trong file .cpp (không mở trong .h)

// Hàm đổi enum FeedbackStatus sang chuỗi chữ để in ra màn hình hoặc xuất CSV
string statusToString(FeedbackStatus status) {
    switch (status) {                                       // Kiểm tra từng giá trị của enum
        case FeedbackStatus::Pending:   return "Pending";   // Đang chờ duyệt
        case FeedbackStatus::Approved:  return "Approved";  // Đã duyệt công khai
        case FeedbackStatus::Escalated: return "Escalated"; // Cảnh báo cần xử lý gấp
        case FeedbackStatus::Resolved:  return "Resolved";  // Đã giải quyết xong sự cố
    }
    return "Unknown";  // Giá trị dự phòng nếu rơi ngoài 4 trạng thái trên
}

// Hàm đổi enum SeverityLevel (mức độ nghiêm trọng) sang chuỗi chữ in hoa
string severityToString(SeverityLevel level) {
    switch (level) {
        case SeverityLevel::Normal:   return "NORMAL";   // Bình thường
        case SeverityLevel::Low:      return "LOW";      // Mức thấp
        case SeverityLevel::High:     return "HIGH";     // Mức cao
        case SeverityLevel::Critical: return "CRITICAL"; // Nghiêm trọng nhất
    }
    return "UNKNOWN";
}

// ============================================================================
// CONSTRUCTOR (Phương thức thiết lập — Lesson 3)
// Dùng danh sách khởi tạo sau dấu `:` để gán ngay giá trị vào 9 biến private,
// rồi kiểm tra hợp lệ dữ liệu (sai thì ném ngoại lệ ngay, không tạo đối tượng lỗi).
// ============================================================================
Feedback::Feedback(const FeedbackInfo& info)
    : id_(info.id),                     // Gán mã đánh giá từ struct FeedbackInfo
      reviewerName_(info.reviewerName), // Gán tên khách hàng
      targetName_(info.targetName),     // Gán tên sản phẩm / chi nhánh
      rating_(info.rating),             // Gán số sao gốc (1..5)
      comment_(info.comment),           // Gán bình luận (cho phép rỗng)
      status_(FeedbackStatus::Pending), // Mới tạo luôn ở trạng thái Pending (chờ duyệt)
      helpfulVotes_(0),                 // Ban đầu có 0 lượt bấm hữu ích
      storeReply_(),                    // Ban đầu cửa hàng chưa trả lời (chuỗi rỗng)
      resolutionNote_() {               // Ban đầu chưa có ghi chú đóng sự cố
    if (id_.empty()) {                  // Cấm mã ID bỏ trống
        throw InvalidFeedbackDataException("Ma danh gia (ID) khong duoc de trong!");
    }
    if (reviewerName_.empty()) {        // Cấm tên khách hàng bỏ trống
        throw InvalidFeedbackDataException("Ten khach hang khong duoc de trong!");
    }
    if (targetName_.empty()) {          // Cấm tên sản phẩm/chi nhánh bỏ trống
        throw InvalidFeedbackDataException("Ten san pham / chi nhanh khong duoc de trong!");
    }
    // Kiểm tra số sao tổng quan phải nằm trong [1, 5]
    validateRating(rating_, "Diem danh gia tong quan");
}

// Hàm protected kiểm tra mọi điểm đánh giá phải nằm trong [1..5]
void Feedback::validateRating(int value, const string& fieldName) {
    if (value < 1 || value > 5) {  // Nếu nhỏ hơn 1 hoặc lớn hơn 5 -> ném InvalidRatingException
        throw InvalidRatingException(fieldName + " phai nam trong khoang tu 1 den 5!");
    }
}

// Hàm protected kẹp điểm quy đổi (sau khi trừ điểm phạt) luôn nằm gọn trong [1.0, 5.0]
double Feedback::clampScore(double score) {
    if (score < 1.0) return 1.0;  // Chặn dưới: không cho âm hoặc dưới 1.0
    if (score > 5.0) return 5.0;  // Chặn trên: không cho vượt quá 5.0
    return score;                 // Hợp lệ thì trả nguyên giá trị
}

// Hàm protected mã hóa ký tự đặc biệt ('|', '\', '\n') trước khi ghi xuống file text
// Mục đích: vì file dùng dấu '|' để ngăn cách các cột, nếu bình luận có '|' mà không đổi
// thành '\|' thì lúc đọc file lại sẽ bị tách nhầm cột!
string Feedback::escapeField(const string& input) {
    string out;                                 // Chuỗi kết quả đã làm sạch
    for (size_t i = 0; i < input.size(); ++i) { // Duyệt từng ký tự trong chuỗi gốc
        char c = input[i];                      // Lấy ký tự tại vị trí i
        if (c == '\\') {
            out += "\\\\";                      // Đổi 1 dấu '\' thành 2 dấu '\\'
        } else if (c == '|') {
            out += "\\|";                       // Đổi '|' thành '\|' để không tách nhầm cột
        } else if (c == '\n') {
            out += "\\n";                       // Đổi ký tự xuống dòng thành 2 chữ "\n"
        } else if (c != '\r') {                 // Bỏ qua ký tự '\r' thừa trên Windows
            out.push_back(c);                   // Ký tự thường giữ nguyên
        }
    }
    return out;                                 // Trả về chuỗi an toàn để ghi file
}

// Duyệt đánh giá công khai: chỉ đổi khi đang ở trạng thái Pending
void Feedback::approve() {
    if (status_ == FeedbackStatus::Pending) {
        status_ = FeedbackStatus::Approved;
    }
}

// Gắn cờ cần xử lý gấp: chỉ đổi nếu sự cố chưa được giải quyết xong (Resolved)
void Feedback::escalate() {
    if (status_ != FeedbackStatus::Resolved) {
        status_ = FeedbackStatus::Escalated;
    }
}

// Tăng lượt bình chọn "Hữu ích" lên +1
void Feedback::markHelpful() {
    ++helpfulVotes_;
}

// Cập nhật nội dung bình luận mới (phục vụ chức năng Update trong CRUD)
void Feedback::setComment(const string& newComment) {
    comment_ = newComment;
}

// Cửa hàng trả lời bình luận của khách (không cho phép gửi câu trả lời rỗng)
void Feedback::replyByStore(const string& reply) {
    if (reply.empty()) {
        throw InvalidFeedbackDataException("Noi dung phan hoi cua cua hang khong duoc de trong!");
    }
    storeReply_ = reply;  // Lưu nội dung phản hồi vào biến private
}

// Đóng sự cố đã giải quyết xong: trả về true nếu đóng thành công, false nếu đã đóng rồi
bool Feedback::resolve(const string& note) {
    if (note.empty()) {                     // Bắt buộc nhân viên ghi rõ đã xử lý thế nào
        throw InvalidFeedbackDataException("Ghi chu ket qua xu ly khong duoc de trong!");
    }
    if (status_ == FeedbackStatus::Resolved) {
        return false;                       // Đã đóng từ trước -> không đóng lặp lại
    }
    resolutionNote_ = note;                 // Lưu ghi chú kết quả xử lý
    status_ = FeedbackStatus::Resolved;     // Đổi trạng thái sang Resolved
    return true;
}

// Khôi phục lại trạng thái cũ của đánh giá khi loadFromFile() đọc dữ liệu từ file text
void Feedback::restoreState(FeedbackStatus status, int helpfulVotes,
                            const string& reply, const string& note) {
    status_ = status;                                       // Khôi phục trạng thái
    helpfulVotes_ = (helpfulVotes >= 0) ? helpfulVotes : 0; // Tránh số vote âm nếu file bị sửa sai
    storeReply_ = reply;                                    // Khôi phục phản hồi của quán
    resolutionNote_ = note;                                 // Khôi phục ghi chú xử lý
}

// ============================================================================
// HÀM HIỂN THỊ CHUẨN (Template Method Pattern — gọi các hàm đa hình bên trong)
// Lớp cha lo khung trên & khung dưới giống nhau; ở giữa gọi hàm ảo `displayDetails()`
// để từng lớp con tự in phần thông số riêng của mình ra màn hình!
// ============================================================================
void Feedback::display() const {
    ios::fmtflags oldFlags = cout.flags();  // Lưu trạng thái định dạng cũ của cout
    streamsize oldPrec = cout.precision();  // Lưu số chữ số thập phân cũ để khôi phục sau

    // 1. In phần đầu chung (gọi hàm đa hình getType() và evaluateSeverity())
    cout << "[" << getType() << "] #" << id_
         << " | Status: " << statusToString(status_)
         << " | Severity: " << severityToString(evaluateSeverity()) << "\n";
    cout << "San pham / Chi nhanh: " << targetName_
         << " | Khach hang: " << reviewerName_ << "\n";
    cout << "Sao goc: " << rating_ << "/5"
         << " | Diem quy doi: " << fixed << setprecision(2) << calculateScore() << "/5.00\n";

    // 2. [Lesson 5 - Đa hình]: Gọi hàm thuần ảo -> tự nhảy vào code của đúng lớp con
    displayDetails();

    // 3. In phần chân trang chung (bình luận, lượt vote, điểm thưởng, hướng xử lý...)
    cout << "Binh luan: " << (comment_.empty() ? "(khong co)" : comment_) << "\n";
    cout << "Luot huu ich: " << helpfulVotes_ << " vote(s) | Diem thuong: +"
         << calculateRewardPoints() << " diem\n";  // Gọi hàm đa hình calculateRewardPoints()

    // Chỉ hiện gợi ý hướng xử lý khi có sự cố (khác Normal) và chưa được đóng (khác Resolved)
    if (evaluateSeverity() != SeverityLevel::Normal && status_ != FeedbackStatus::Resolved) {
        cout << ">>> HUONG XU LY: " << generateActionPlan() << "\n";
    }
    if (!storeReply_.empty()) {             // Nếu cửa hàng đã trả lời thì in ra
        cout << "Phan hoi cua hang: " << storeReply_ << "\n";
    }
    if (!resolutionNote_.empty()) {         // Nếu đã đóng sự cố thì in ghi chú kết quả
        cout << "Ket qua xu ly: " << resolutionNote_ << "\n";
    }

    cout.flags(oldFlags);                   // Trả lại định dạng ban đầu cho cout
    cout.precision(oldPrec);
}

// Đóng gói toàn bộ đối tượng thành 1 dòng chữ ngăn cách bởi dấu '|' để lưu xuống file .txt
string Feedback::serialize() const {
    return getTag() + "|" +                             // Cột 0: Nhãn nhận diện lớp con
           escapeField(id_) + "|" +                     // Cột 1: Mã ID
           escapeField(reviewerName_) + "|" +           // Cột 2: Tên khách hàng
           escapeField(targetName_) + "|" +             // Cột 3: Tên sản phẩm/chi nhánh
           to_string(rating_) + "|" +                   // Cột 4: Số sao gốc (1..5)
           escapeField(comment_) + "|" +                // Cột 5: Bình luận
           to_string(static_cast<int>(status_)) + "|" + // Cột 6: Mã số trạng thái (0..3)
           to_string(helpfulVotes_) + "|" +             // Cột 7: Lượt vote hữu ích
           escapeField(storeReply_) + "|" +             // Cột 8: Phản hồi cửa hàng
           escapeField(resolutionNote_) + "|" +         // Cột 9: Ghi chú kết quả xử lý
           serializeDetails();                          // Cột 10+: Các trường riêng của từng lớp con
}
