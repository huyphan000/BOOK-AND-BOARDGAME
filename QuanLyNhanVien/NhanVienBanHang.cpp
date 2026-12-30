#include "NhanVienBanHang.h"
#include "TienIchNhanVien.h"
#include <cmath>

using namespace std;

using namespace tien_ich_nhan_vien;

NhanVienBanHang::NhanVienBanHang(const string& hoTen, const string& soDienThoai, const NgayVaoLam& ngayVaoLam,
                                 double luongCoBan, KhuVuc khuVuc, double chiTieu)
    : NhanVien(hoTen, soDienThoai, ngayVaoLam, luongCoBan), khuVuc_(khuVuc), chiTieu_(chiTieu) {
    kiemTra(khuVuc);
    if (!isfinite(chiTieu) || chiTieu < CHI_TIEU_TOI_THIEU)
        throw LoiNhanVien("Chỉ tiêu doanh số tối thiểu là 1000000 VND");
    kiemTraSoTien(chiTieu);
    capMaNhanVien("SA");
}

string NhanVienBanHang::layChucVu() const { return "Nhân viên bán hàng (NhanVienBanHang)"; }

void NhanVienBanHang::hienThi(ostream& luongXuat) const {
    luongXuat << "======== NHÂN VIÊN BÁN HÀNG ========\n";
    NhanVien::hienThi(luongXuat);
    luongXuat << "Khu vực           : " << thanhChuoi(khuVuc_) << '\n'
              << "Chỉ tiêu doanh số : " << dinhDangTien(chiTieu_) << '\n'
              << "=====================================================\n";
}
