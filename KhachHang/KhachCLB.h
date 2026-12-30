#ifndef KHACH_CLB_H
#define KHACH_CLB_H

#include "KhachDoiTac.h"

// 2.2 Câu lạc bộ (KhachCLB):
//     Hạn mức 20 món | <= 40 thành viên: 15% | > 40 thành viên: 20%
class KhachCLB : public KhachDoiTac {
private:
    string loaiCLB;  // Loại hình CLB (Trường học, Cộng đồng, ...)
    int soThanhVien; // Số lượng thành viên

public:
    KhachCLB(const string& ma, const string& sdt, const string& mail,
             const string& toChuc, const string& dc, const string& loai,
             int thanhVien, int dangMuon = 0);

    int layHanMucMuon(const NgayThang& homNay) const override;
    double tinhGiamGia(const NgayThang& homNay) const override;
    void hienThi() const override;
};

#endif
