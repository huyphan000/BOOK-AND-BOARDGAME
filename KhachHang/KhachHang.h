#ifndef KHACH_HANG_H
#define KHACH_HANG_H

#include <iostream>
#include <string>
#include "NgayThang.h"

using namespace std;

// LỚP GỐC TRỪU TƯỢNG: KhachHang - Chứa thông tin và hành vi chung của mọi KH
class KhachHang {
private:
    string maKH;         // Mã khách hàng (VD: KH01, DT01)
    int soMonDangMuon;   // Số món đồ đang mượn hiện tại
    static int tongSoKH; // Đếm tổng số khách hàng đang tồn tại

protected:
    string soDT, email, diaChi; // Số điện thoại, email, địa chỉ

public:
    KhachHang(const string& ma, const string& sdt, const string& mail,
              const string& dc, int dangMuon = 0);
    virtual ~KhachHang(); // Hàm hủy ảo giải phóng đúng lớp con

    static int layTongSoKH(); // Lấy tổng số khách hàng hiện có

    // Các hàm getter
    string layMaKH() const;
    int laySoMonDangMuon() const;

    // Các hàm setter cập nhật thông tin liên hệ
    void datSoDT(const string& sdt);
    void datEmail(const string& mail);
    void datDiaChi(const string& dc);

    // Các phương thức thuần ảo (bắt buộc lớp con cài đặt)
    virtual string layTen() const = 0;                               // Tên KH
    virtual double tinhGiamGia(const NgayThang& homNay) const = 0;   // Giảm giá
    virtual int layHanMucMuon(const NgayThang& homNay) const = 0;    // Hạn mức

    // Phương thức ảo có hành vi mặc định
    virtual double tinhGiamThucTe(const NgayThang& homNay) const; // % giảm thực tế

    // Nghiệp vụ thuê / trả đồ
    bool coTheMuon(int soLuong, const NgayThang& homNay) const;
    bool muonDo(int soLuong, const NgayThang& homNay);
    bool traDo(int soLuong);

    virtual void hienThi() const; // In thông tin chung của khách hàng
};

#endif
