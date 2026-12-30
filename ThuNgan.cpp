#include "ThuNgan.h"
#include "TienIchNhanVien.h"

using namespace std;

using namespace tien_ich_nhan_vien;

ThuNgan::ThuNgan(const string& hoTen, const string& soDienThoai, const NgayVaoLam& ngayVaoLam,
                 double luongCoBan, int soQuay, CaLam caLam)
    : NhanVien(hoTen, soDienThoai, ngayVaoLam, luongCoBan), soQuay_(soQuay), caLam_(caLam) {
    if (soQuay < 1 || soQuay > SO_QUAY_TOI_DA)
        throw LoiNhanVien("Số quầy phải từ 1 đến 10");
    kiemTra(caLam);
    capMaNhanVien("CA");
}

string ThuNgan::layChucVu() const { return "Thu ngân (ThuNgan)"; }

void ThuNgan::hienThi(ostream& luongXuat) const {
    luongXuat << "=============== THU NGÂN ===============\n";
    // [OOP] Kế thừa: dùng lại hàm của lớp cha trước khi in số quầy và ca làm riêng.
    NhanVien::hienThi(luongXuat);
    luongXuat << "Quầy số      : " << soQuay_ << '\n'
              << "Ca làm việc  : " << thanhChuoi(caLam_) << '\n'
              << "==================================================\n";
}
