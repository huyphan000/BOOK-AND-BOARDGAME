#pragma once

#include "NhanVien.h"

// [OOP] Kế thừa: nhân viên kho dùng dữ liệu chung của NhanVien và có thêm khu vực kho.
class NhanVienKho : public NhanVien {
public:
    NhanVienKho(const string& hoTen, const string& soDienThoai, const NgayVaoLam& ngayVaoLam,
                double luongCoBan, KhuVuc khuVuc);
    // [OOP] Đa hình: ghi đè hai hàm ảo để hiển thị đúng thông tin nhân viên kho.
    string layChucVu() const override;
    void hienThi(ostream& luongXuat) const override;

private:
    KhuVuc khuVuc_;
};
