#ifndef KHACH_THUONG_H
#define KHACH_THUONG_H

#include "KhachCaNhan.h"

// 1.1 Khách thường (KhachThuong): Hạn mức 3 món | Mặc định 0% | Tháng SN 25%
class KhachThuong : public KhachCaNhan {
public:
    KhachThuong(const string& ma, const string& sdt, const string& mail,
                const string& ten, const NgayThang& ns, const string& gt,
                const string& dc, int dangMuon = 0);

    int layHanMucMuon(const NgayThang& homNay) const override;
    double tinhGiamGia(const NgayThang& homNay) const override;
    void hienThi() const override;
};

#endif
