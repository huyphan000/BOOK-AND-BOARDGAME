// ============================================================================
// RewardSystem.h — Lớp hỗ trợ độc lập: Hệ thống Tích điểm & Đổi Voucher
// Tách riêng nhiệm vụ tính thưởng khỏi FeedbackManager (Nguyên lý Đơn nhiệm - SRP)
// và gọi hàm đa hình `fb->calculateRewardPoints()` trên từng đối tượng Feedback*.
// ============================================================================
#ifndef FEEDBACK_MODULE_REWARD_SYSTEM_H
#define FEEDBACK_MODULE_REWARD_SYSTEM_H

#include "Feedback.h"  // Nhúng lớp cơ sở Feedback để gọi hàm public calculateRewardPoints()

#include <string>      // Dùng std::string
#include <vector>      // Dùng std::vector<Feedback*>

class RewardSystem {
public:
    // Hàm static (gọi trực tiếp bằng `RewardSystem::...` không cần tạo biến đối tượng):
    // 1. Cộng dồn tổng điểm thưởng của 1 khách hàng theo tên
    static int getCustomerTotalPoints(const std::vector<Feedback*>& list,
                                      const std::string& customerName);

    // 2. Quy đổi tổng số điểm thành hạng Voucher ưu đãi (Đồng / Bạc / VIP)
    static std::string determineVoucherTier(int totalPoints);

    // 3. Gom nhóm theo tên khách hàng, sắp xếp từ điểm cao -> thấp và in bảng đổi Voucher
    static void displayCustomerRewards(const std::vector<Feedback*>& list);
};

#endif
