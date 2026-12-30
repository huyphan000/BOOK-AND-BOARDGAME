#ifndef DOI_TAC_SU_KIEN_H
#define DOI_TAC_SU_KIEN_H

#include "KhachDoiTac.h"

// 2.3 Đối tác Sự kiện (DoiTacSuKien):
//     Hạn mức 40 món | < 3 ngày: 15% | >= 3 ngày: 25%
class DoiTacSuKien : public KhachDoiTac {
private:
    string tenSuKien; // Tên sự kiện / chương trình
    int soNgaySK;     // Số ngày diễn ra sự kiện

public:
    DoiTacSuKien(const string& ma, const string& sdt, const string& mail,
                 const string& toChuc, const string& dc, const string& tenSK,
                 int soNgay, int dangMuon = 0);

    int layHanMucMuon(const NgayThang& homNay) const override;
    double tinhGiamGia(const NgayThang& homNay) const override;
    void hienThi() const override;
};

#endif
