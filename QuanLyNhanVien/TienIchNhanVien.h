#pragma once

#include "NhanVien.h"
#include <cstddef>

using namespace std;

// Các quy tắc dùng chung cho phần nhập liệu và các lớp nhân viên.
namespace tien_ich_nhan_vien {
    constexpr size_t SO_BYTE_HO_TEN_TOI_DA = 100;
    constexpr size_t DO_DAI_SO_DIEN_THOAI = 10;
    constexpr int SO_QUAY_TOI_DA = 10;
    constexpr double CHI_TIEU_TOI_THIEU = 1000000;

    string catKhoangTrang(const string& chuoi);
    bool soDienThoaiHopLe(const string& soDienThoai);
    void kiemTraSoTien(double soTien);
    void kiemTra(CaLam caLam);
    void kiemTra(KhuVuc khuVuc);
}
