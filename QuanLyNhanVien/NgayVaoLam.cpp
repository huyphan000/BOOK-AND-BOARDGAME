#include "NgayVaoLam.h"
#include "LoiNhanVien.h"
#include <ctime>
#include <iomanip>
#include <sstream>

using namespace std;

NgayVaoLam::NgayVaoLam(int ngay, int thang, int nam) : ngay_(ngay), thang_(thang), nam_(nam) {
    if (nam < 1900 || nam > 2100)
        throw LoiNhanVien("Năm không hợp lệ (chỉ nhận từ 1900 đến 2100)");
    if (thang < 1 || thang > 12)
        throw LoiNhanVien("Tháng không hợp lệ (phải từ 1 đến 12)");
    if (ngay < 1 || ngay > soNgayTrongThang(thang, nam))
        throw LoiNhanVien("Ngày không hợp lệ: tháng này không có ngày " + to_string(ngay));
}

int NgayVaoLam::layNgay() const { return ngay_; }
int NgayVaoLam::layThang() const { return thang_; }
int NgayVaoLam::layNam() const { return nam_; }

bool NgayVaoLam::laNamNhuan(int nam) {
    return (nam % 4 == 0 && nam % 100 != 0) || nam % 400 == 0;
}

int NgayVaoLam::soNgayTrongThang(int thang, int nam) {
    static const int soNgay[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    return thang == 2 && laNamNhuan(nam) ? 29 : soNgay[thang - 1];
}

NgayVaoLam NgayVaoLam::homNay() {
    time_t thoiDiemHienTai = time(nullptr);
    tm thoiGian{};
#ifdef _MSC_VER
    if (localtime_s(&thoiGian, &thoiDiemHienTai) != 0)
        throw LoiNhanVien("Không đọc được ngày hiện tại của hệ thống");
#else
    const tm* conTroThoiGian = localtime(&thoiDiemHienTai);
    if (!conTroThoiGian) throw LoiNhanVien("Không đọc được ngày hiện tại của hệ thống");
    thoiGian = *conTroThoiGian;
#endif
    return NgayVaoLam(thoiGian.tm_mday, thoiGian.tm_mon + 1, thoiGian.tm_year + 1900);
}

string NgayVaoLam::dinhDang() const {
    ostringstream luongXuat;
    luongXuat << setfill('0') << setw(2) << ngay_ << '/' << setw(2) << thang_ << '/' << setw(4) << nam_;
    return luongXuat.str();
}

bool NgayVaoLam::operator<(const NgayVaoLam& ngayKhac) const {
    if (nam_ != ngayKhac.nam_) return nam_ < ngayKhac.nam_;
    if (thang_ != ngayKhac.thang_) return thang_ < ngayKhac.thang_;
    return ngay_ < ngayKhac.ngay_;
}

bool NgayVaoLam::operator==(const NgayVaoLam& ngayKhac) const {
    return nam_ == ngayKhac.nam_ && thang_ == ngayKhac.thang_ && ngay_ == ngayKhac.ngay_;
}
