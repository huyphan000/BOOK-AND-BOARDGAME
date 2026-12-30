#include "DoiTacSuKien.h"

DoiTacSuKien::DoiTacSuKien(
    const string& ma, const string& sdt, const string& mail,
    const string& toChuc, const string& dc, const string& tenSK,
    int soNgay, int dangMuon)
    : KhachDoiTac(ma, sdt, mail, toChuc, dc, dangMuon) {
    tenSuKien = tenSK;
    if (soNgay > 0) soNgaySK = soNgay;
    else soNgaySK = 1;
}

int DoiTacSuKien::layHanMucMuon(const NgayThang&) const {
    return 40;
}

// tinhGiamGia: Sự kiện từ 3 ngày giảm 25%, dưới 3 ngày giảm 15%
double DoiTacSuKien::tinhGiamGia(const NgayThang&) const {
    if (soNgaySK >= 3) return 0.25;
    else return 0.15;
}

void DoiTacSuKien::hienThi() const {
    KhachDoiTac::hienThi();
    cout << "Phân khúc: Sự kiện | Tên SK: " << tenSuKien
         << " | Thời lượng: " << soNgaySK << " ngày\n";
}
