#include "KhachDoiTac.h"

KhachDoiTac::KhachDoiTac(
    const string& ma, const string& sdt, const string& mail,
    const string& toChuc, const string& dc, int dangMuon)
    : KhachHang(ma, sdt, mail, dc, dangMuon) {
    tenToChuc = toChuc;
}

string KhachDoiTac::layTen() const { return tenToChuc; }

void KhachDoiTac::hienThi() const {
    KhachHang::hienThi();
    cout << "Tổ chức: " << tenToChuc << "\n";
}
