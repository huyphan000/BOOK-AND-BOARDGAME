#pragma once

#include "NhanVien.h"

// [OOP] Kế thừa: quản lý dùng lại các thuộc tính của NhanVien và có cách hiển thị riêng.
class QuanLyCuaHang : public NhanVien {
public:
    QuanLyCuaHang(const string& hoTen, const string& soDienThoai, const NgayVaoLam& ngayVaoLam, double luongCoBan);
    // [OOP] Đa hình: ghi đè hai hàm ảo để hiển thị đúng thông tin quản lý cửa hàng.
    string layChucVu() const override;
    void hienThi(ostream& luongXuat) const override;
};
