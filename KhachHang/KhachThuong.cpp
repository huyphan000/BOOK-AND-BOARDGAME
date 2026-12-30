#include "KhachThuong.h"

KhachThuong::KhachThuong(
    const string& ma, const string& sdt, const string& mail,
    const string& ten, const NgayThang& ns, const string& gt,
    const string& dc, int dangMuon)
    : KhachCaNhan(ma, sdt, mail, ten, ns, gt, dc, dangMuon) {}

int KhachThuong::layHanMucMuon(const NgayThang&) const { return 3; }

double KhachThuong::tinhGiamGia(const NgayThang&) const {
    return 0.0;
}

void KhachThuong::hienThi() const {
    KhachCaNhan::hienThi();
    cout << "Phân khúc: Khách thường\n";
}
