#pragma once

#include "NgayVaoLam.h"
#include "LoiNhanVien.h"
#include <ostream>
#include <string>

using namespace std;

enum class CaLam { Sang, Chieu, Toi };
enum class KhuVuc { TruyenTranh, TroChoiTrenBan, TongHop };

string thanhChuoi(CaLam caLam);
string thanhChuoi(KhuVuc khuVuc);

class NhanVien {
public:
    virtual ~NhanVien() = default;
    NhanVien(const NhanVien&) = delete;
    NhanVien& operator=(const NhanVien&) = delete;

    // [OOP] Trừu tượng: layChucVu() là hàm thuần ảo nên không thể tạo trực tiếp NhanVien.
    // Mỗi lớp nhân viên cụ thể phải cung cấp cách xác định chức vụ của mình.
    virtual string layChucVu() const = 0;
    // [OOP] Đa hình: mỗi lớp con có thể ghi đè hienThi() để in thông tin riêng.
    virtual void hienThi(ostream& luongXuat) const;

    // [OOP] Đóng gói: hàm lấy thông tin cho phép đọc, hàm cập nhật kiểm tra dữ liệu trước khi lưu.
    const string& layMaNhanVien() const;
    const string& layHoTen() const;
    const string& laySoDienThoai() const;
    const NgayVaoLam& layNgayVaoLam() const;
    double layLuongCoBan() const;

    void datHoTen(const string& hoTen);
    void datSoDienThoai(const string& soDienThoai);
    void datLuongCoBan(double luongCoBan);
    static string dinhDangTien(double soTien);
    friend ostream& operator<<(ostream& luongXuat, const NhanVien& nhanVien);

protected:
    NhanVien(const string& hoTen, const string& soDienThoai, const NgayVaoLam& ngayVaoLam, double luongCoBan);
    // [OOP] Đóng gói: lớp con được gọi capMaNhanVien(), còn mã bên ngoài không được gọi trực tiếp.
    void capMaNhanVien(const string& tienTo);

private:
    // [OOP] Đóng gói: private ngăn lớp con và mã bên ngoài sửa trực tiếp dữ liệu chung.
    string maNhanVien_, hoTen_, soDienThoai_;
    NgayVaoLam ngayVaoLam_;
    double luongCoBan_;
};
