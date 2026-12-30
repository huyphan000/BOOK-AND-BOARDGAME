#include "QuanLyCuaHang.h"

using namespace std;

QuanLyCuaHang::QuanLyCuaHang(const string& hoTen, const string& soDienThoai, const NgayVaoLam& ngayVaoLam,
                           double luongCoBan) : NhanVien(hoTen, soDienThoai, ngayVaoLam, luongCoBan) {
    capMaNhanVien("SM");
}

string QuanLyCuaHang::layChucVu() const { return "Quản lý cửa hàng (QuanLyCuaHang)"; }

void QuanLyCuaHang::hienThi(ostream& luongXuat) const {
    luongXuat << "========== QUẢN LÝ CỬA HÀNG ==========\n";
    NhanVien::hienThi(luongXuat);
    luongXuat << "=====================================================\n";
}
