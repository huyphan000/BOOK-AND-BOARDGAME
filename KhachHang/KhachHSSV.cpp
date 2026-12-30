#include "KhachHSSV.h"

KhachHSSV::KhachHSSV(
    const string& ma, const string& sdt, const string& mail,
    const string& ten, const NgayThang& ns, const string& gt,
    const string& dc, const string& mssv, const string& truong,
    const NgayThang& han, int dangMuon)
    : KhachCaNhan(ma, sdt, mail, ten, ns, gt, dc, dangMuon) {
    maSV = mssv;
    tenTruong = truong;
    hanThe = han;
}

// layNgayHetHan: Lấy ngày hết hạn thẻ HSSV (từ IGiaHan)
NgayThang KhachHSSV::layNgayHetHan() const { return hanThe; }

// daHetHan: Kiểm tra thẻ HSSV đã hết hạn so với homNay chưa
bool KhachHSSV::daHetHan(const NgayThang& homNay) const {
    return !hanThe.lonHonHoacBang(homNay);
}

// giaHan: Gia hạn thẻ HSSV (hạn mới phải sau hạn cũ)
bool KhachHSSV::giaHan(const NgayThang& hanMoi) {
    if (hanThe.lonHonHoacBang(hanMoi)) return false;
    hanThe = hanMoi;
    return true;
}

// layHanMucMuon: Thẻ còn hạn mượn 5 món, hết hạn về 3 món
int KhachHSSV::layHanMucMuon(const NgayThang& homNay) const {
    if (!daHetHan(homNay)) return 5;
    else return 3;
}

// tinhGiamGia: Thẻ còn hạn giảm 15%, hết hạn 0%
double KhachHSSV::tinhGiamGia(const NgayThang& homNay) const {
    if (!daHetHan(homNay)) return 0.15;
    else return 0.0;
}

// tinhGiamSinhNhat: Tháng sinh nhật giảm 30% (còn hạn) hoặc 25% (hết hạn)
double KhachHSSV::tinhGiamSinhNhat(const NgayThang& homNay) const {
    if (!daHetHan(homNay)) return 0.30;
    else return 0.25;
}

void KhachHSSV::hienThi() const {
    KhachCaNhan::hienThi();
    cout << "Phân khúc: HSSV | MSSV: " << maSV
         << " | Trường: " << tenTruong << " | Hạn thẻ: ";
    hanThe.hienThi();
    cout << "\n";
}
