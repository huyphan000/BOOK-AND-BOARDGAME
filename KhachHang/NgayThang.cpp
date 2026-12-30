#include "NgayThang.h"

// laNamNhuan: Kiểm tra năm nhuận
bool NgayThang::laNamNhuan(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

// soNgayTrongThang: Trả về số ngày tối đa của tháng m trong năm y
int NgayThang::soNgayTrongThang(int m, int y) {
    if (m == 4 || m == 6 || m == 9 || m == 11) return 30;
    if (m == 2) {
        if (laNamNhuan(y)) return 29;
        else return 28;
    }
    return 31;
}

// hopLe: Kiểm tra ngày/tháng/năm có tồn tại hợp lệ không
bool NgayThang::hopLe(int d, int m, int y) {
    return y > 0 && m >= 1 && m <= 12 && d >= 1 && d <= soNgayTrongThang(m, y);
}

// NgayThang (Constructor): Khởi tạo ngày tháng và chuẩn hóa tính hợp lệ
NgayThang::NgayThang(int d, int m, int y) {
    if (y > 0) nam = y;
    else nam = 2026;

    if (m >= 1 && m <= 12) thang = m;
    else thang = 1;

    if (d >= 1 && d <= soNgayTrongThang(thang, nam)) ngay = d;
    else ngay = 1;
}

int NgayThang::layThang() const { return thang; }

// lonHonHoacBang: Kiểm tra ngày này >= ngày khac không
bool NgayThang::lonHonHoacBang(const NgayThang& khac) const {
    if (nam != khac.nam) return nam > khac.nam;
    if (thang != khac.thang) return thang > khac.thang;
    return ngay >= khac.ngay;
}

// sangChuoi: Chuyển ngày thành chuỗi "dd/mm/yyyy"
string NgayThang::sangChuoi() const {
    string chuoiNgay = to_string(ngay);
    if (ngay < 10) chuoiNgay = "0" + chuoiNgay;
    string chuoiThang = to_string(thang);
    if (thang < 10) chuoiThang = "0" + chuoiThang;
    return chuoiNgay + "/" + chuoiThang + "/" + to_string(nam);
}

// hienThi: In ngày tháng ra màn hình
void NgayThang::hienThi() const {
    cout << sangChuoi();
}
