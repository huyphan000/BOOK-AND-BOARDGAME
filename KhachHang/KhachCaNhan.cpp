#include "KhachCaNhan.h"

KhachCaNhan::KhachCaNhan(
    const string& ma, const string& sdt, const string& mail,
    const string& ten, const NgayThang& ns, const string& gt,
    const string& dc, int dangMuon)
    : KhachHang(ma, sdt, mail, dc, dangMuon) {
    ngaySinh = ns;
    gioiTinh = gt;
    hoTen = ten;
}

string KhachCaNhan::layTen() const { return hoTen; }

// tinhGiamSinhNhat: Mức giảm tháng sinh nhật mặc định 25%
double KhachCaNhan::tinhGiamSinhNhat(const NgayThang&) const {
    return 0.25;
}

// tinhGiamThucTe: Trùng tháng sinh lấy mức giảm SN, ngược lại lấy mặc định
double KhachCaNhan::tinhGiamThucTe(const NgayThang& homNay) const {
    if (ngaySinh.layThang() == homNay.layThang())
        return tinhGiamSinhNhat(homNay);
    return tinhGiamGia(homNay);
}

void KhachCaNhan::hienThi() const {
    KhachHang::hienThi();
    cout << "Họ tên: " << hoTen << " | Giới tính: " << gioiTinh
         << " | Ngày sinh: ";
    ngaySinh.hienThi();
    cout << "\n";
}
