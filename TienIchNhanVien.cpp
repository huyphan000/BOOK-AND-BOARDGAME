#include "TienIchNhanVien.h"
#include <cmath>
#include <limits>

using namespace std;

namespace tien_ich_nhan_vien {
    string catKhoangTrang(const string& chuoi) {
        const auto viTriDau = chuoi.find_first_not_of(" \t\r\n");
        if (viTriDau == string::npos) return "";
        return chuoi.substr(viTriDau, chuoi.find_last_not_of(" \t\r\n") - viTriDau + 1);
    }

    bool soDienThoaiHopLe(const string& soDienThoai) {
        return soDienThoai.size() == DO_DAI_SO_DIEN_THOAI && soDienThoai[0] == '0'
            && soDienThoai.find_first_not_of("0123456789") == string::npos;
    }

    void kiemTraSoTien(double soTien) {
        const double gioiHan = static_cast<double>((numeric_limits<long long>::max)());
        if (!isfinite(soTien) || soTien <= -gioiHan || soTien >= gioiHan)
            throw LoiNhanVien("Số tiền phải hữu hạn và nằm trong giới hạn lưu trữ");
    }

    void kiemTra(CaLam caLam) {
        if (caLam != CaLam::Sang && caLam != CaLam::Chieu && caLam != CaLam::Toi)
            throw LoiNhanVien("Ca làm việc không hợp lệ");
    }

    void kiemTra(KhuVuc khuVuc) {
        if (khuVuc != KhuVuc::TruyenTranh && khuVuc != KhuVuc::TroChoiTrenBan && khuVuc != KhuVuc::TongHop)
            throw LoiNhanVien("Khu vực làm việc không hợp lệ");
    }
}

string thanhChuoi(CaLam caLam) {
    switch (caLam) {
    case CaLam::Sang:   return "Ca sáng (7h-12h)";
    case CaLam::Chieu: return "Ca chiều (12h-17h)";
    case CaLam::Toi:   return "Ca tối (17h-22h)";
    }
    return "Không xác định";
}

string thanhChuoi(KhuVuc khuVuc) {
    switch (khuVuc) {
    case KhuVuc::TruyenTranh:     return "Truyện tranh";
    case KhuVuc::TroChoiTrenBan: return "Boardgame";
    case KhuVuc::TongHop:    return "Tổng hợp";
    }
    return "Không xác định";
}
