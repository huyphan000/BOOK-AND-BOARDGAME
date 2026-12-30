#ifndef KHACH_CA_NHAN_H
#define KHACH_CA_NHAN_H

#include "KhachHang.h"

// NHÁNH 1: KHÁCH CÁ NHÂN (KhachCaNhan) - Kế thừa KhachHang
class KhachCaNhan : public KhachHang {
private:
    NgayThang ngaySinh; // Ngày sinh
    string gioiTinh;    // Giới tính

protected:
    string hoTen; // Họ và tên

public:
    KhachCaNhan(const string& ma, const string& sdt, const string& mail,
                const string& ten, const NgayThang& ns, const string& gt,
                const string& dc, int dangMuon = 0);

    string layTen() const override;

    virtual double tinhGiamSinhNhat(const NgayThang& homNay) const; // Giảm tháng SN
    double tinhGiamThucTe(const NgayThang& homNay) const override;
    void hienThi() const override;
};

#endif
