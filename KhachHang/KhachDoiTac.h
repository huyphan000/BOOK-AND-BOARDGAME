#ifndef KHACH_DOI_TAC_H
#define KHACH_DOI_TAC_H

#include "KhachHang.h"

// NHÁNH 2: ĐỐI TÁC / TỔ CHỨC (KhachDoiTac) - Kế thừa KhachHang
class KhachDoiTac : public KhachHang {
protected:
    string tenToChuc; // Tên tổ chức / quán cafe / CLB / đơn vị sự kiện

public:
    KhachDoiTac(const string& ma, const string& sdt, const string& mail,
                const string& toChuc, const string& dc, int dangMuon = 0);

    string layTen() const override;
    void hienThi() const override;
};

#endif
