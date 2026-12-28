// ============================================================================
// RewardSystem.cpp — Cài đặt Hệ thống Tích điểm thưởng & Quy đổi Voucher
// ============================================================================
#include "RewardSystem.h"  // Nhúng khai báo lớp RewardSystem

#include <algorithm>  // Dùng hàm sort() để sắp xếp bảng điểm thưởng từ cao -> thấp
#include <iostream>   // Dùng cout để in bảng
#include <map>        // Dùng map để gom nhóm tổng điểm theo từng tên khách hàng

using namespace std;

// Không gian tên ẩn danh: chỉ dùng nội bộ bên trong file RewardSystem.cpp
namespace {

// Struct tạm lưu 1 hàng trên bảng xếp hạng điểm thưởng khách hàng
struct CustomerRewardRow {
    string customerName;  // Tên khách hàng
    int reviewCount;      // Số lượng đánh giá khách đã gửi
    int totalPoints;      // Tổng điểm thưởng tích lũy được
};

// Hàm so sánh cho sort(): khách có điểm thưởng cao hơn đứng trước; bằng điểm thì nhiều đánh giá hơn đứng trước
bool compareRewardRow(const CustomerRewardRow& a, const CustomerRewardRow& b) {
    if (a.totalPoints != b.totalPoints) return a.totalPoints > b.totalPoints;
    return a.reviewCount > b.reviewCount;
}

}  // namespace

// Cộng dồn tổng điểm thưởng của 1 khách hàng cụ thể trong danh sách `list`
int RewardSystem::getCustomerTotalPoints(const vector<Feedback*>& list,
                                         const string& customerName) {
    int total = 0;                                       // Biến cộng dồn điểm
    for (size_t i = 0; i < list.size(); ++i) {           // Duyệt từng con trỏ Feedback* trong danh sách
        if (list[i]->getReviewerName() == customerName) {// Nếu đúng tên khách hàng cần tính
            total += list[i]->calculateRewardPoints();   // [Đa hình]: tự gọi đúng công thức thưởng của từng lớp con
        }
    }
    return total;                                        // Trả về tổng điểm
}

// Quy đổi tổng điểm thưởng thành hạng Voucher ưu đãi tương ứng
string RewardSystem::determineVoucherTier(int totalPoints) {
    if (totalPoints >= 100) {  // Mốc >= 100 điểm: hạng VIP cao nhất
        return "VOUCHER VIP: Mien phi 1 ngay thue Board Game / Truyen";
    }
    if (totalPoints >= 60) {   // Mốc 60..99 điểm: hạng Bạc
        return "VOUCHER BAC: Giam 20% + Tang 1 nuoc uong tai quan";
    }
    if (totalPoints >= 30) {   // Mốc 30..59 điểm: hạng Đồng
        return "VOUCHER DONG: Giam 10% don thue/mua tiep theo";
    }
    // Dưới 30 điểm: chưa đủ mốc đổi Voucher
    return "Chua du diem doi Voucher (can toi thieu 30 diem)";
}

// Gom nhóm tất cả khách hàng, tính tổng điểm + Voucher và in bảng xếp hạng điểm thưởng
void RewardSystem::displayCustomerRewards(const vector<Feedback*>& list) {
    if (list.empty()) {  // Danh sách trống thì báo và thoát sớm
        cout << "Chua co danh gia nao de tinh diem thuong.\n";
        return;
    }

    // Dùng map gom nhóm: key = tên khách hàng, value = cặp {số lượt đánh giá, tổng điểm thưởng}
    map<string, pair<int, int>> stats;
    for (size_t i = 0; i < list.size(); ++i) {
        const string name = list[i]->getReviewerName();          // Lấy tên khách hàng
        stats[name].first += 1;                                  // Tăng số lượng đánh giá lên 1
        stats[name].second += list[i]->calculateRewardPoints();  // Cộng dồn điểm thưởng (đa hình!)
    }

    // Đổ kết quả từ map sang vector<CustomerRewardRow> để dùng sort() sắp xếp theo điểm
    vector<CustomerRewardRow> rows;
    for (map<string, pair<int, int>>::const_iterator it = stats.begin();
         it != stats.end(); ++it) {
        CustomerRewardRow row;
        row.customerName = it->first;        // Tên khách hàng
        row.reviewCount = it->second.first;  // Số bài đánh giá
        row.totalPoints = it->second.second; // Tổng điểm thưởng
        rows.push_back(row);                 // Đưa hàng vào mảng rows
    }

    // Sắp xếp danh sách khách hàng theo tổng điểm giảm dần
    sort(rows.begin(), rows.end(), compareRewardRow);

    // In bảng kết quả kèm hạng Voucher quy đổi của từng khách
    cout << "=============== BANG TICH DIEM THUONG & DOI VOUCHER ===============\n";
    for (size_t i = 0; i < rows.size(); ++i) {
        cout << "  " << (i + 1) << ". " << rows[i].customerName
             << " | " << rows[i].totalPoints << " diem (" << rows[i].reviewCount << " danh gia)\n"
             << "     -> Uu dai: " << determineVoucherTier(rows[i].totalPoints) << "\n";
    }
    cout << "===================================================================\n";
}
