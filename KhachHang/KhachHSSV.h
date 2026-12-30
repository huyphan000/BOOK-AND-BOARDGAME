#ifndef KHACH_HSSV_H
#define KHACH_HSSV_H

#include "KhachCaNhan.h"
#include "IGiaHan.h"

// 1.2 Khách HSSV (KhachHSSV) - Đa kế thừa KhachCaNhan + IGiaHan
//     Thẻ còn hạn: 5 món, giảm 15% (SN 30%) | Hết hạn: 3 món, giảm 0% (SN 25%)
class KhachHSSV : public KhachCaNhan, public IGiaHan {
private:
    string maSV, tenTruong; // MSSV và tên trường
    NgayThang hanThe;       // Ngày hết hạn thẻ HSSV

public:
    KhachHSSV(const string& ma, const string& sdt, const string& mail,
              const string& ten, const NgayThang& ns, const string& gt,
              const string& dc, const string& mssv, const string& truong,
              const NgayThang& han, int dangMuon = 0);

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
