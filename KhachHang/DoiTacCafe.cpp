#include "DoiTacCafe.h"

DoiTacCafe::DoiTacCafe(
    const string& ma, const string& sdt, const string& mail,
    const string& toChuc, const string& dc, int thangHD, int dangMuon)
    : KhachDoiTac(ma, sdt, mail, toChuc, dc, dangMuon) {
    if (thangHD > 0) soThangHD = thangHD;
    else soThangHD = 1;
}

int DoiTacCafe::layHanMucMuon(const NgayThang&) const {
    return 80;
}

// tinhGiamGia: Hợp đồng từ 6 tháng giảm 35%, dưới 6 tháng giảm 25%
double DoiTacCafe::tinhGiamGia(const NgayThang&) const {
    if (soThangHD >= 6) return 0.35;
    else return 0.25;
}

void DoiTacCafe::hienThi() const {
    KhachDoiTac::hienThi();
    cout << "Phân khúc: Quán Cafe | Hợp đồng: "
         << soThangHD << " tháng\n";
}
