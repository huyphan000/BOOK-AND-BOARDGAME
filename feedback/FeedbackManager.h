// ============================================================================
// FeedbackManager.h — Lớp quản lý danh sách đa hình theo bài giảng Thầy Hiển
// (Lesson 5 Slide 4 & 10: Con trỏ lớp cơ sở Feedback* + cấp phát động new/delete
//  + Lesson 3 Slide 13: Luật Bộ Ba — Copy Constructor, operator=, Destructor)
// ============================================================================
#ifndef FEEDBACK_MODULE_FEEDBACK_MANAGER_H
#define FEEDBACK_MODULE_FEEDBACK_MANAGER_H

#include "Feedback.h"  // Nhúng lớp cơ sở trừu tượng Feedback

#include <cstddef>     // Dùng std::size_t cho chỉ số và đếm phần tử
#include <string>      // Dùng std::string
#include <vector>      // Dùng std::vector để lưu danh sách con trỏ động

class FeedbackManager {
private:
    // [Lesson 5 - Slide 4 & 10]: Mảng con trỏ lớp cơ sở (Feedback*) lưu chung cả 8 lớp con
    // -> giúp gọi các hàm ảo (calculateScore, evaluateSeverity...) tự chạy đúng lớp con!
    std::vector<Feedback*> list_;

    // Thùng rác lưu tạm các đánh giá vừa xóa để hỗ trợ Hoàn tác xóa (Undo Delete).
    // Mọi con trỏ trong trash_ cũng được sao chép sâu và `delete` sạch trong Rule of Three!
    std::vector<Feedback*> trash_;

public:
    FeedbackManager() {}  // Constructor mặc định: tự tạo 2 vector rỗng

    // [Lesson 3 - Slide 13]: LUẬT BỘ BA (Rule of Three) bắt buộc khi lớp tự quản lý `new`/`delete`:
    // 1. Copy Constructor: sao chép sâu (deep copy) cả list_ và trash_ bằng hàm đa hình clone()
    FeedbackManager(const FeedbackManager& other);
    // 2. Toán tử gán (=): xóa bộ nhớ cũ rồi sao chép sâu từ `other` (tránh lỗi Double Free!)
    FeedbackManager& operator=(const FeedbackManager& other);
    // 3. Destructor: giải phóng toàn bộ bộ nhớ đã cấp phát bằng `new` ở cả list_ và trash_
    ~FeedbackManager();

    // --- NHÓM 1: CRUD & THÙNG RÁC HOÀN TÁC (Undo Delete) ---
    bool addFeedback(Feedback* fb);             // Thêm đánh giá (trùng ID -> tự delete & ném ngoại lệ)
    Feedback* findById(const std::string& id) const; // Tìm đánh giá theo mã ID (không thấy trả nullptr)
    bool removeFeedback(const std::string& id); // Xóa mềm: chuyển đánh giá từ list_ sang thùng rác trash_
    bool undoLastDelete();                      // Khôi phục đánh giá vừa xóa gần nhất từ trash_ về list_
    int emptyTrash();                           // Dọn sạch thùng rác: gọi `delete` giải phóng bộ nhớ thật
    std::size_t getTrashCount() const { return trash_.size(); } // Đếm số đánh giá đang nằm trong thùng rác
    bool resolveFeedback(const std::string& id, const std::string& note); // Đóng sự cố theo mã ID

    // --- NHÓM 2: TÌM KIẾM, LỌC & PHÁT HIỆN BẤT THƯỜNG ---
    void displayByTarget(const std::string& keyword) const; // Tìm gần đúng theo tên sản phẩm / chi nhánh
    void displayByTag(const std::string& tag) const;        // Lọc đúng theo loại (VD: "BG_RENTAL", "MEMBERSHIP")
    void displayLowRated(double maxScore = 2.5) const;      // Lọc các đánh giá điểm thấp <= maxScore
    void displaySuspiciousFeedbacks() const;                // Phát hiện lệch sao bất thường hoặc bình luận spam

    // --- NHÓM 3: THỐNG KÊ, BIỂU ĐỒ SAO & TÍCH ĐIỂM VOUCHER ---
    double calculateAverageScore() const;            // Tính điểm quy đổi trung bình toàn cửa hàng
    void displayAll() const;                         // In toàn bộ danh sách đánh giá
    void displayUrgentIssues() const;                // In các sự cố mức High / Critical chưa đóng
    void displayTargetRanking() const;               // Xếp hạng sản phẩm / chi nhánh từ cao -> thấp
    void displayTopHelpful(std::size_t topN = 3) const; // In Top N đánh giá có nhiều vote hữu ích nhất
    void displayStarDistribution() const;            // Vẽ biểu đồ cột phân bố sao (5 sao -> 1 sao)
    void displaySummaryReport() const;               // In báo cáo tổng quan + biểu đồ phân bố sao
    void displayRewardBoard() const;                 // Gọi RewardSystem in bảng tích điểm & đổi Voucher

    // --- NHÓM 4: LƯU / ĐỌC FILE & XUẤT EXCEL (.CSV) ---
    bool saveToFile(const std::string& filePath) const; // Lưu toàn bộ đánh giá xuống file văn bản (.txt)
    int loadFromFile(const std::string& filePath);      // Đọc lại từ file .txt và tự tạo đúng từng lớp con
    bool exportToCSV(const std::string& filePath) const;// Xuất bảng Excel (.csv chuẩn UTF-8 BOM)
};

#endif
