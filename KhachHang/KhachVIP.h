#ifndef KHACH_VIP_H
#define KHACH_VIP_H

#include "KhachCaNhan.h"
#include "IGiaHan.h"

// 1.3 Khách VIP (KhachVIP) - Đa kế thừa KhachCaNhan + IGiaHan
//     VIP còn hạn: 10 món, giảm 25% (SN 35%) | Hết hạn: 3 món, giảm 0% (SN 25%)
class KhachVIP : public KhachCaNhan, public IGiaHan {
private:
    NgayThang hanVIP;     // Ngày hết hạn gói VIP
    double phiThuongNien; // Phí duy trì VIP hằng năm

public:
    KhachVIP(const string& ma, const string& sdt, const string& mail,
             const string& ten, const NgayThang& ns, const string& gt,
             const string& dc, const NgayThang& han,
             double phi = 120000.0, int dangMuon = 0);

    // Thực thi interface IGiaHan
    NgayThang layNgayHetHan() const override;
    bool daHetHan(const NgayThang& homNay) const override;
    bool giaHan(const NgayThang& hanMoi) override;

    int layHanMucMuon(const NgayThang& homNay) const override;
    double tinhGiamGia(const NgayThang& homNay) const override;
    double tinhGiamSinhNhat(const NgayThang& homNay) const override;
    void hienThi() const override;
};

#endif
