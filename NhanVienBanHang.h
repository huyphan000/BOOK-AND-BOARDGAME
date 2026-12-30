#pragma once

#include "NhanVien.h"

// [OOP] Kế thừa: nhân viên bán hàng bổ sung khu vực và chỉ tiêu doanh số.
class NhanVienBanHang : public NhanVien {
public:
    NhanVienBanHang(const string& hoTen, const string& soDienThoai, const NgayVaoLam& ngayVaoLam,
                    double luongCoBan, KhuVuc khuVuc, double chiTieu);
    // [OOP] Đa hình: ghi đè hai hàm ảo để hiển thị đúng thông tin nhân viên bán hàng.
    string layChucVu() const override;
    void hienThi(ostream& luongXuat) const override;

private:
    KhuVuc khuVuc_;
    double chiTieu_;
};
