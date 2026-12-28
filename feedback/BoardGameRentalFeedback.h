// ============================================================================
// BoardGameRentalFeedback.h — LỚP CON 3: Đánh giá sau khi THUÊ Board Game
// Kế thừa đa tầng (Tầng 2): Feedback -> RentalFeedback -> BoardGameRentalFeedback
// (Lưu ý nghiệp vụ: cửa hàng chỉ CHO THUÊ Board Game, KHÔNG bán mới Board Game)
// ============================================================================
#ifndef FEEDBACK_MODULE_BOARD_GAME_RENTAL_FEEDBACK_H
#define FEEDBACK_MODULE_BOARD_GAME_RENTAL_FEEDBACK_H

#include "RentalFeedback.h"  // Nhúng lớp cha trung gian RentalFeedback

#include <string>

class BoardGameRentalFeedback : public RentalFeedback {
private:
    // 3 thuộc tính riêng chỉ có ở nghiệp vụ Thuê Board Game
    int completeness_;          // Điểm độ đầy đủ quân cờ, xúc xắc, thẻ bài trong hộp (1..5)
    int rulebookClarity_;       // Điểm độ dễ hiểu của sách luật chơi đi kèm (1..5)
    std::string missingPieces_; // Liệt kê linh kiện bị thiếu (để trống "" nếu đủ 100%)

    // 3 hàm nội bộ ghi đè từ lớp cha Feedback
    void displayDetails() const override;
    std::string getTag() const override { return "BG_RENTAL"; }
    std::string serializeDetails() const override;

public:
    // Constructor: nhận info + 2 tham số RentalFeedback + 3 tham số riêng của Thuê Board Game
    BoardGameRentalFeedback(const FeedbackInfo& info, int rentalDays, bool durationEnough,
                            int completeness, int rulebookClarity,
                            const std::string& missingPieces = "");

    // [Lesson 3 - Slide 5]: Các hàm get đọc thuộc tính private an toàn
    int getCompleteness() const { return completeness_; }        // Lấy điểm độ đầy đủ linh kiện
    int getRulebookClarity() const { return rulebookClarity_; }  // Lấy điểm độ dễ hiểu luật chơi
    std::string getMissingPieces() const { return missingPieces_; } // Lấy danh sách linh kiện bị thiếu

    // [Lesson 5 - Đa hình]: Cài đặt lại 5 hàm thuần ảo + clone()
    std::string getType() const override { return "Board Game Rental Feedback"; }
    double calculateScore() const override;
    SeverityLevel evaluateSeverity() const override;
    std::string generateActionPlan() const override;
    int calculateRewardPoints() const override;
    Feedback* clone() const override { return new BoardGameRentalFeedback(*this); }
};

#endif
