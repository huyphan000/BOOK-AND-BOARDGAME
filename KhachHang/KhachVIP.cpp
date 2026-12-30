#include "KhachVIP.h"

KhachVIP::KhachVIP(
    const string& ma, const string& sdt, const string& mail,
    const string& ten, const NgayThang& ns, const string& gt,
    const string& dc, const NgayThang& han, double phi, int dangMuon)
    : KhachCaNhan(ma, sdt, mail, ten, ns, gt, dc, dangMuon) {
    hanVIP = han;
    if (phi >= 0) phiThuongNien = phi;
    else phiThuongNien = 120000.0;
}

// layNgayHetHan: Lấy ngày hết hạn gói VIP (từ IGiaHan)
NgayThang KhachVIP::layNgayHetHan() const { return hanVIP; }

// daHetHan: Kiểm tra gói VIP đã hết hạn so với homNay chưa
bool KhachVIP::daHetHan(const NgayThang& homNay) const {
    return !hanVIP.lonHonHoacBang(homNay);
}

// giaHan: Gia hạn gói VIP (hạn mới phải sau hạn cũ)
bool KhachVIP::giaHan(const NgayThang& hanMoi) {
    if (hanVIP.lonHonHoacBang(hanMoi)) return false;
    hanVIP = hanMoi;
    return true;
}

// layHanMucMuon: VIP còn hạn mượn 10 món, hết hạn về 3 món
int KhachVIP::layHanMucMuon(const NgayThang& homNay) const {
    if (!daHetHan(homNay)) return 10;
    else return 3;
}

// tinhGiamGia: VIP còn hạn giảm 25%, hết hạn 0%
double KhachVIP::tinhGiamGia(const NgayThang& homNay) const {
    if (!daHetHan(homNay)) return 0.25;
    else return 0.0;
}

// tinhGiamSinhNhat: Tháng sinh nhật giảm 35% (còn hạn) hoặc 25% (hết hạn)
double KhachVIP::tinhGiamSinhNhat(const NgayThang& homNay) const {
    if (!daHetHan(homNay)) return 0.35;
    else return 0.25;
}

void KhachVIP::hienThi() const {
    KhachCaNhan::hienThi();
    cout << "Phân khúc: VIP | Phí: " << (long long)phiThuongNien
         << " VNĐ | Hạn VIP: ";
    hanVIP.hienThi();
    cout << "\n";
}
