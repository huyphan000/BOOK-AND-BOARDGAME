#include "NhanVien.h"
#include "TienIchNhanVien.h"
#include <cmath>
#include <iomanip>
#include <limits>
#include <map>
#include <sstream>

using namespace std;

using namespace tien_ich_nhan_vien;

NhanVien::NhanVien(const string& hoTen, const string& soDienThoai, const NgayVaoLam& ngayVaoLam, double luongCoBan)
    : ngayVaoLam_(ngayVaoLam), luongCoBan_(0) {
    datHoTen(hoTen);
    datSoDienThoai(soDienThoai);
    datLuongCoBan(luongCoBan);
    if (NgayVaoLam::homNay() < ngayVaoLam) throw LoiNhanVien("Ngày vào làm không được ở tương lai");
}

const string& NhanVien::layMaNhanVien() const { return maNhanVien_; }
const string& NhanVien::layHoTen() const { return hoTen_; }
const string& NhanVien::laySoDienThoai() const { return soDienThoai_; }
const NgayVaoLam& NhanVien::layNgayVaoLam() const { return ngayVaoLam_; }
double NhanVien::layLuongCoBan() const { return luongCoBan_; }

void NhanVien::datHoTen(const string& hoTen) {
    const string giaTri = catKhoangTrang(hoTen);
    if (giaTri.empty() || giaTri.size() > SO_BYTE_HO_TEN_TOI_DA)
        throw LoiNhanVien("Họ tên không được trống và không quá 100 byte UTF-8");
    hoTen_ = giaTri;
}

void NhanVien::datSoDienThoai(const string& soDienThoai) {
    if (!soDienThoaiHopLe(soDienThoai))
        throw LoiNhanVien("Số điện thoại phải gồm đúng 10 chữ số và bắt đầu bằng 0");
    soDienThoai_ = soDienThoai;
}

void NhanVien::datLuongCoBan(double luongCoBan) {
    // [OOP] Đóng gói: chỉ cập nhật biến private khi mức lương hợp lệ.
    kiemTraSoTien(luongCoBan);
    if (luongCoBan < 0) throw LoiNhanVien("Lương cơ bản không được âm");
    luongCoBan_ = luongCoBan;
}

void NhanVien::capMaNhanVien(const string& tienTo) {
    static map<string, int> boDemTheoTienTo;
    if (!maNhanVien_.empty()) throw LoiNhanVien("Nhân viên đã được cấp mã");
    int& soThuTu = boDemTheoTienTo[tienTo];
    if (soThuTu == (numeric_limits<int>::max)()) throw LoiNhanVien("Đã hết số thứ tự nhân viên");
    ostringstream boTaoMa;
    boTaoMa << tienTo << '-' << setfill('0') << setw(4) << soThuTu + 1;
    maNhanVien_ = boTaoMa.str();
    ++soThuTu;
}

string NhanVien::dinhDangTien(double soTien) {
    kiemTraSoTien(soTien);
    const double daLamTron = round(soTien);
    kiemTraSoTien(daLamTron);
    const long long giaTri = static_cast<long long>(daLamTron);
    string chuSo = to_string(giaTri < 0 ? -giaTri : giaTri);
    for (size_t viTri = chuSo.size(); viTri > 3; viTri -= 3) chuSo.insert(viTri - 3, ".");
    return (giaTri < 0 ? "-" : "") + chuSo + " VND";
}

void NhanVien::hienThi(ostream& luongXuat) const {
    // [OOP] Trừu tượng: NhanVien chỉ cần gọi layChucVu(), từng lớp con quyết định tên chức vụ.
    luongXuat << "Mã nhân viên : " << maNhanVien_ << '\n'
              << "Họ tên       : " << hoTen_ << '\n'
              << "Chức vụ      : " << layChucVu() << '\n'
              << "Điện thoại   : " << soDienThoai_ << '\n'
              << "Ngày vào làm : " << ngayVaoLam_.dinhDang() << '\n'
              << "Lương cơ bản : " << dinhDangTien(luongCoBan_) << '\n';
}

ostream& operator<<(ostream& luongXuat, const NhanVien& nhanVien) {
    // [OOP] Đa hình: qua tham chiếu NhanVien, C++ gọi hienThi() của đúng loại nhân viên thực tế.
    nhanVien.hienThi(luongXuat);
    return luongXuat;
}
