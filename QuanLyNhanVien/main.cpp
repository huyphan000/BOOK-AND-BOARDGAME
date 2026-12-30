#if !defined(KHONG_DUNG_MAIN_NHAN_VIEN) && !defined(STAFF_NO_MAIN)

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include "DanhSachNhanVien.h"
#include "TienIchNhanVien.h"
#include "KetThucNhap.h"
#include "ThuNgan.h"
#include "NhanVienKho.h"
#include "QuanLyCuaHang.h"
#include "NhanVienBanHang.h"
#include <cmath>
#include <exception>
#include <iostream>
#include <limits>
#include <sstream>

using namespace std;
using namespace tien_ich_nhan_vien;

namespace {
    string docDong(const string& loiNhac) {
        cout << loiNhac;
        string dong;
        if (!getline(cin, dong)) throw KetThucNhap();
        return catKhoangTrang(dong);
    }

    template<class Kieu>
    Kieu nhapSo(const string& loiNhac, Kieu nhoNhat, Kieu lonNhat) {
        for (;;) {
            istringstream boDoc(docDong(loiNhac));
            Kieu giaTri{};
            char kyTuThua;
            if ((boDoc >> giaTri) && !(boDoc >> kyTuThua) &&
                isfinite(static_cast<double>(giaTri)) && giaTri >= nhoNhat && giaTri <= lonNhat)
                return giaTri;
            cout << "Giá trị không hợp lệ. Nhập một số từ " << nhoNhat << " đến " << lonNhat << ".\n";
        }
    }

    string nhapHoTen() {
        for (;;) {
            const string hoTen = docDong("Họ và tên: ");
            if (!hoTen.empty() && hoTen.size() <= SO_BYTE_HO_TEN_TOI_DA) return hoTen;
            cout << "Họ tên không được trống và không quá 100 byte UTF-8.\n";
        }
    }

    string nhapSoDienThoai() {
        for (;;) {
            const string soDienThoai = docDong("Số điện thoại: ");
            if (soDienThoaiHopLe(soDienThoai)) return soDienThoai;
            cout << "Số điện thoại phải có đúng 10 chữ số và bắt đầu bằng 0.\n";
        }
    }

    NgayVaoLam nhapNgayVaoLam() {
        for (;;) {
            istringstream boDoc(docDong("Ngày vào làm (dd/mm/yyyy): "));
            int ngay, thang, nam;
            char dauGachThuNhat, dauGachThuHai, kyTuThua;
            if (!(boDoc >> ngay >> dauGachThuNhat >> thang >> dauGachThuHai >> nam) ||
                dauGachThuNhat != '/' || dauGachThuHai != '/' || (boDoc >> kyTuThua)) {
                cout << "Nhập ngày theo dạng dd/mm/yyyy, ví dụ 15/03/2024.\n";
                continue;
            }
            try {
                const NgayVaoLam ngayVaoLam(ngay, thang, nam);
                if (NgayVaoLam::homNay() < ngayVaoLam) throw LoiNhanVien("Ngày vào làm không được ở tương lai");
                return ngayVaoLam;
            }
            catch (const LoiNhanVien& loi) {
                cout << loi.what() << ". Nhập lại.\n";
            }
        }
    }

    double nhapSoTien(const string& loiNhac, double nhoNhat) {
        const double lonNhat = nextafter(static_cast<double>((numeric_limits<long long>::max)()), 0.0);
        return nhapSo<double>(loiNhac, nhoNhat, lonNhat);
    }

    double nhapLuongCoBan() {
        return nhapSoTien("Lương cơ bản (VND, ví dụ 7000000): ", 0.0);
    }

    KhuVuc nhapKhuVuc() {
        cout << "Khu vực: 1. Truyện tranh | 2. Boardgame | 3. Tổng hợp\n";
        return static_cast<KhuVuc>(nhapSo<int>("Chọn khu vực: ", 1, 3) - 1);
    }

    NhanVien* chonNhanVienTheoMa(DanhSachNhanVien& danhSach) {
        const string maNhanVien = docDong("Mã nhân viên: ");
        NhanVien* nhanVien = danhSach.timTheoMa(maNhanVien);
        if (!nhanVien) cout << "Không tìm thấy nhân viên có mã " << maNhanVien << ".\n";
        return nhanVien;
    }

    void nhapNhanVien(DanhSachNhanVien& danhSach) {
        cout << "\n--- THÊM NHÂN VIÊN ---\n"
             << "1. Thu ngân (ThuNgan)\n2. Nhân viên kho (NhanVienKho)\n"
             << "3. Quản lý cửa hàng (QuanLyCuaHang)\n4. Nhân viên bán hàng (NhanVienBanHang)\n0. Hủy\n";
        const int chucVu = nhapSo<int>("Chọn chức vụ: ", 0, 4);
        if (chucVu == 0) return;

        const string hoTen = nhapHoTen();
        const string soDienThoai = nhapSoDienThoai();
        const NgayVaoLam ngayVaoLam = nhapNgayVaoLam();
        const double luongCoBan = nhapLuongCoBan();
        NhanVien* nhanVienMoi = nullptr;
        switch (chucVu) {
        case 1: {
            const int soQuay = nhapSo<int>("Quầy làm việc (1-10): ", 1, SO_QUAY_TOI_DA);
            cout << "Ca làm: 1. Sáng (7h-12h) | 2. Chiều (12h-17h) | 3. Tối (17h-22h)\n";
            const auto caLam = static_cast<CaLam>(nhapSo<int>("Chọn ca: ", 1, 3) - 1);
            nhanVienMoi = danhSach.themNhanVien<ThuNgan>(hoTen, soDienThoai, ngayVaoLam, luongCoBan, soQuay, caLam);
            break;
        }
        case 2:
            nhanVienMoi = danhSach.themNhanVien<NhanVienKho>(hoTen, soDienThoai, ngayVaoLam, luongCoBan, nhapKhuVuc());
            break;
        case 3:
            nhanVienMoi = danhSach.themNhanVien<QuanLyCuaHang>(hoTen, soDienThoai, ngayVaoLam, luongCoBan);
            break;
        case 4: {
            const KhuVuc khuVuc = nhapKhuVuc();
            const double chiTieu = nhapSoTien("Chỉ tiêu doanh số tháng (VND, tối thiểu 1000000): ",
                                            CHI_TIEU_TOI_THIEU);
            nhanVienMoi = danhSach.themNhanVien<NhanVienBanHang>(hoTen, soDienThoai, ngayVaoLam, luongCoBan, khuVuc, chiTieu);
            break;
        }
        default: return;
        }
        cout << "Đã thêm nhân viên: " << nhanVienMoi->layMaNhanVien() << " | " << nhanVienMoi->layHoTen()
             << " | " << nhanVienMoi->layChucVu() << '\n';
    }

    void timNhanVien(DanhSachNhanVien& danhSach) {
        cout << "\nTìm theo: 1. Mã nhân viên | 2. Họ tên | 3. Chức vụ\n";
        const int luaChon = nhapSo<int>("Chọn cách tìm: ", 1, 3);
        if (luaChon == 1) {
            if (const NhanVien* nhanVien = chonNhanVienTheoMa(danhSach)) cout << *nhanVien;
            return;
        }
        const string tuKhoa = docDong("Từ khóa: ");
        if (tuKhoa.empty()) {
            cout << "Từ khóa không được để trống.\n";
            return;
        }
        const auto ketQua = luaChon == 2 ? danhSach.timTheoTen(tuKhoa) : danhSach.timTheoChucVu(tuKhoa);
        cout << "Tìm thấy " << ketQua.size() << " nhân viên.\n";
        for (const NhanVien* nhanVien : ketQua) cout << *nhanVien << '\n';
    }

    void suaNhanVien(DanhSachNhanVien& danhSach) {
        NhanVien* nhanVien = chonNhanVienTheoMa(danhSach);
        if (!nhanVien) return;
        cout << "Đang sửa: " << nhanVien->layHoTen() << '\n'
             << "1. Họ tên | 2. Số điện thoại | 3. Lương cơ bản | 0. Hủy\n";
        switch (nhapSo<int>("Chọn thông tin cần sửa: ", 0, 3)) {
        case 0: return;
        case 1: nhanVien->datHoTen(nhapHoTen()); break;
        case 2: nhanVien->datSoDienThoai(nhapSoDienThoai()); break;
        case 3: nhanVien->datLuongCoBan(nhapLuongCoBan()); break;
        }
        cout << "Đã cập nhật nhân viên " << nhanVien->layMaNhanVien() << ".\n";
    }

    void xoaNhanVien(DanhSachNhanVien& danhSach) {
        const NhanVien* nhanVien = chonNhanVienTheoMa(danhSach);
        if (!nhanVien) return;
        const string maNhanVien = nhanVien->layMaNhanVien();
        cout << "Xóa " << maNhanVien << " | " << nhanVien->layHoTen() << " khỏi danh sách?\n";
        if (nhapSo<int>("1. Xác nhận xóa | 0. Hủy: ", 0, 1) == 0) return;
        if (danhSach.xoaTheoMa(maNhanVien)) cout << "Đã xóa nhân viên " << maNhanVien << ".\n";
    }

    int chayTrinhDonNhanVien() {
        DanhSachNhanVien danhSach;
        cout << "QUẢN LÝ NHÂN VIÊN CỬA HÀNG TRUYỆN TRANH VÀ BOARDGAME\n"
             << "Danh sách ban đầu trống. Dữ liệu chỉ lưu trong lần chạy hiện tại.\n";
        for (;;) {
            cout << "\n========== QUẢN LÝ NHÂN VIÊN (" << danhSach.soLuong() << " người) ==========\n"
                 << "1. Thêm nhân viên\n2. Xem danh sách nhân viên\n3. Tìm kiếm nhân viên\n"
                 << "4. Sửa thông tin nhân viên\n5. Xóa nhân viên\n0. Thoát\n";
            try {
                switch (nhapSo<int>("Lựa chọn: ", 0, 5)) {
                case 0: cout << "Đã thoát chương trình.\n"; return 0;
                case 1: nhapNhanVien(danhSach); break;
                case 2: danhSach.hienThiTatCa(); break;
                case 3: timNhanVien(danhSach); break;
                case 4: suaNhanVien(danhSach); break;
                case 5: xoaNhanVien(danhSach); break;
                }
            }
            catch (const LoiNhanVien& loi) {
                cout << "Không thực hiện được: " << loi.what() << ".\n";
            }
        }
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    try {
        return chayTrinhDonNhanVien();
    }
    catch (const KetThucNhap& loi) {
        cout << '\n' << loi.what() << '\n';
        return 0;
    }
    catch (const exception& loi) {
        cerr << "Không thể tiếp tục: " << loi.what() << '\n';
        return 1;
    }
}
#endif // Chạy riêng phân hệ nhân viên
