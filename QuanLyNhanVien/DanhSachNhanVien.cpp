#include "DanhSachNhanVien.h"

using namespace std;

namespace {
    string chuyenChuThuongAscii(string chuoi) {
        for (char& kyTu : chuoi) {
            if (kyTu >= 'A' && kyTu <= 'Z') kyTu += 'a' - 'A';
        }
        return chuoi;
    }
}

size_t DanhSachNhanVien::soLuong() const { return danhSach_.size(); }

NhanVien* DanhSachNhanVien::timTheoMa(const string& maNhanVien) const {
    for (const auto& nhanVien : danhSach_) {
        if (nhanVien->layMaNhanVien() == maNhanVien) return nhanVien.get();
    }
    return nullptr;
}

vector<NhanVien*> DanhSachNhanVien::timTheoTen(const string& tuKhoa) const {
    return timKiem(tuKhoa, false);
}

vector<NhanVien*> DanhSachNhanVien::timTheoChucVu(const string& tuKhoa) const {
    return timKiem(tuKhoa, true);
}

vector<NhanVien*> DanhSachNhanVien::timKiem(const string& tuKhoa, bool theoChucVu) const {
    const string tuKhoaThuong = chuyenChuThuongAscii(tuKhoa);
    vector<NhanVien*> ketQua;
    for (const auto& nhanVien : danhSach_) {
        const string chuoi = theoChucVu ? nhanVien->layChucVu() : nhanVien->layHoTen();
        if (chuyenChuThuongAscii(chuoi).find(tuKhoaThuong) != string::npos) ketQua.push_back(nhanVien.get());
    }
    return ketQua;
}

bool DanhSachNhanVien::xoaTheoMa(const string& maNhanVien) {
    for (auto viTri = danhSach_.begin(); viTri != danhSach_.end(); ++viTri) {
        if ((*viTri)->layMaNhanVien() == maNhanVien) {
            danhSach_.erase(viTri);
            return true;
        }
    }
    return false;
}

void DanhSachNhanVien::hienThiTatCa(ostream& luongXuat) const {
    if (danhSach_.empty()) luongXuat << "(Danh sách nhân viên trống)\n";
    // [OOP] Đa hình: toán tử << gọi hienThi() theo loại nhân viên thực tế.
    for (const auto& nhanVien : danhSach_) luongXuat << *nhanVien << '\n';
}
