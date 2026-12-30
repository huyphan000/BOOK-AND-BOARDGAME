#ifndef DOI_TAC_CAFE_H
#define DOI_TAC_CAFE_H

#include "KhachDoiTac.h"

// 2.1 Đối tác Quán Cafe (DoiTacCafe):
//     Hạn mức 80 món | Hợp đồng < 6 tháng: 25% | >= 6 tháng: 35%
class DoiTacCafe : public KhachDoiTac {
private:
    int soThangHD; // Số tháng ký hợp đồng

public:
    DoiTacCafe(const string& ma, const string& sdt, const string& mail,
               const string& toChuc, const string& dc,
               int thangHD, int dangMuon = 0);

    int layHanMucMuon(const NgayThang& homNay) const override;
    double tinhGiamGia(const NgayThang& homNay) const override;
    void hienThi() const override;
};

#endif
