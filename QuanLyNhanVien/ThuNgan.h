#pragma once

#include "NhanVien.h"

// [OOP] Kế thừa: thu ngân là một nhân viên, có thêm số quầy và ca làm.
class ThuNgan : public NhanVien {
public:
    ThuNgan(const string& hoTen, const string& soDienThoai, const NgayVaoLam& ngayVaoLam,
            double luongCoBan, int soQuay, CaLam caLam);
    // [OOP] Đa hình: override giúp kiểm tra hai hàm này ghi đè đúng hàm ảo của NhanVien.
    string layChucVu() const override;
    void hienThi(ostream& luongXuat) const override;

private:
    int soQuay_;
    CaLam caLam_;
};
