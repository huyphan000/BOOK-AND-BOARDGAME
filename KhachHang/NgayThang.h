#ifndef NGAY_THANG_H
#define NGAY_THANG_H

#include <iostream>
#include <string>

using namespace std;

// LỚP NGÀY THÁNG (NgayThang) - Quản lý ngày/tháng/năm cho ngày sinh và hạn thẻ
class NgayThang {
private:
    int ngay, thang, nam; // Ngày, tháng, năm

    static bool laNamNhuan(int y);            // Kiểm tra năm nhuận
    static int soNgayTrongThang(int m, int y); // Số ngày tối đa trong tháng

public:
    static bool hopLe(int d, int m, int y);      // Kiểm tra ngày hợp lệ
    NgayThang(int d = 1, int m = 1, int y = 2026); // Khởi tạo ngày hợp lệ

    int layThang() const; // Lấy tháng (chỉ đọc, dùng xét tháng sinh nhật)

    bool lonHonHoacBang(const NgayThang& khac) const; // Kiểm tra ngày này >= khac
    string sangChuoi() const;                         // Chuyển thành "dd/mm/yyyy"
    void hienThi() const;                             // In ngày tháng ra màn hình
};

#endif
