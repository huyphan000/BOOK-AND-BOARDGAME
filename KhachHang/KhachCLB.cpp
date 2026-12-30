#include "KhachCLB.h"

KhachCLB::KhachCLB(
    const string& ma, const string& sdt, const string& mail,
    const string& toChuc, const string& dc, const string& loai,
    int thanhVien, int dangMuon)
    : KhachDoiTac(ma, sdt, mail, toChuc, dc, dangMuon) {
    loaiCLB = loai;
    if (thanhVien > 0) soThanhVien = thanhVien;
    else soThanhVien = 1;
}

int KhachCLB::layHanMucMuon(const NgayThang&) const { return 20; }

// tinhGiamGia: Trên 40 thành viên giảm 20%, ngược lại giảm 15%
double KhachCLB::tinhGiamGia(const NgayThang&) const {
    if (soThanhVien > 40) return 0.20;
    else return 0.15;
}

void KhachCLB::hienThi() const {
    KhachDoiTac::hienThi();
    cout << "Phân khúc: Câu lạc bộ | Loại: " << loaiCLB
         << " | Thành viên: " << soThanhVien << "\n";
}
