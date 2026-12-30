#include "NhanVienKho.h"
#include "TienIchNhanVien.h"

using namespace std;

using namespace tien_ich_nhan_vien;

NhanVienKho::NhanVienKho(const string& hoTen, const string& soDienThoai, const NgayVaoLam& ngayVaoLam,
                         double luongCoBan, KhuVuc khuVuc)
    : NhanVien(hoTen, soDienThoai, ngayVaoLam, luongCoBan), khuVuc_(khuVuc) {
    kiemTra(khuVuc);
    capMaNhanVien("IC");
}

string NhanVienKho::layChucVu() const { return "Nhân viên kho (NhanVienKho)"; }

void NhanVienKho::hienThi(ostream& luongXuat) const {
    luongXuat << "========== NHÂN VIÊN KHO ==========\n";
    NhanVien::hienThi(luongXuat);
    luongXuat << "Khu vực      : " << thanhChuoi(khuVuc_) << '\n'
              << "====================================================\n";
}
