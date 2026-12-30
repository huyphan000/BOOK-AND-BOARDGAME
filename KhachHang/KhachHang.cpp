#include "KhachHang.h"

// Khởi tạo giá trị ban đầu cho biến tĩnh tongSoKH
int KhachHang::tongSoKH = 0;

// KhachHang (Constructor): Khởi tạo thông tin cơ bản và tăng biến đếm tổng KH
KhachHang::KhachHang(const string& ma, const string& sdt, const string& mail,
                     const string& dc, int dangMuon) {
    maKH = ma;
    soDT = sdt;
    email = mail;
    diaChi = dc;
    if (dangMuon >= 0) soMonDangMuon = dangMuon;
    else soMonDangMuon = 0;
    tongSoKH++;
}

// ~KhachHang: Hàm hủy ảo giảm biến đếm tổng KH
KhachHang::~KhachHang() {
    tongSoKH--;
}

int KhachHang::layTongSoKH() { return tongSoKH; }
string KhachHang::layMaKH() const { return maKH; }
int KhachHang::laySoMonDangMuon() const { return soMonDangMuon; }

void KhachHang::datSoDT(const string& sdt) { if (!sdt.empty()) soDT = sdt; }
void KhachHang::datEmail(const string& mail) { if (!mail.empty()) email = mail; }
void KhachHang::datDiaChi(const string& dc) { if (!dc.empty()) diaChi = dc; }

// tinhGiamThucTe: Tính % giảm giá thực tế hôm nay
double KhachHang::tinhGiamThucTe(const NgayThang& homNay) const {
    return tinhGiamGia(homNay);
}

// coTheMuon: Kiểm tra khách có đủ hạn mức để mượn thêm soLuong món không
bool KhachHang::coTheMuon(int soLuong, const NgayThang& homNay) const {
    return soLuong > 0 && soMonDangMuon + soLuong <= layHanMucMuon(homNay);
}

// muonDo: Cộng thêm số món đang mượn nếu hợp lệ
bool KhachHang::muonDo(int soLuong, const NgayThang& homNay) {
    if (!coTheMuon(soLuong, homNay)) return false;
    soMonDangMuon += soLuong;
    return true;
}

// traDo: Trừ bớt số món đang mượn khi khách trả đồ
bool KhachHang::traDo(int soLuong) {
    if (soLuong <= 0 || soLuong > soMonDangMuon) return false;
    soMonDangMuon -= soLuong;
    return true;
}

// hienThi: In thông tin chung của khách hàng
void KhachHang::hienThi() const {
    cout << "------------------------------------------\n";
    cout << "Mã KH: " << maKH << " | SĐT: " << soDT << "\n";
    cout << "Email: " << email << " | Địa chỉ: " << diaChi << "\n";
    cout << "Đang mượn: " << soMonDangMuon << " món\n";
}
