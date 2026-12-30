#pragma once

#include "NhanVien.h"
#include <cstddef>
#include <iostream>
#include <memory>
#include <type_traits>
#include <utility>
#include <vector>

using namespace std;

class DanhSachNhanVien {
public:
    // Hàm mẫu cần có phần định nghĩa ở đây để các tệp khác có thể gọi themNhanVien<Kieu>().
    template<class Kieu, class... KieuThamSo>
    Kieu* themNhanVien(KieuThamSo&&... thamSo) {
        static_assert(is_base_of<NhanVien, Kieu>::value && !is_abstract<Kieu>::value,
                      "Kiểu được chọn phải là lớp nhân viên cụ thể kế thừa NhanVien");
        auto nhanVienMoi = make_unique<Kieu>(forward<KieuThamSo>(thamSo)...);
        Kieu* conTroNhanVien = nhanVienMoi.get();
        danhSach_.push_back(move(nhanVienMoi));
        return conTroNhanVien;
    }

    size_t soLuong() const;
    // Các con trỏ trả về chỉ dùng khi nhân viên vẫn còn trong danh sách.
    NhanVien* timTheoMa(const string& maNhanVien) const;
    vector<NhanVien*> timTheoTen(const string& tuKhoa) const;
    vector<NhanVien*> timTheoChucVu(const string& tuKhoa) const;
    bool xoaTheoMa(const string& maNhanVien);
    void hienThiTatCa(ostream& luongXuat = cout) const;

private:
    // [OOP] Đa hình: con trỏ kiểu NhanVien cho phép lưu cả bốn loại nhân viên cùng nhau.
    vector<unique_ptr<NhanVien>> danhSach_;
    // [OOP] Trừu tượng: người gọi chọn tìm theo tên hoặc chức vụ, lớp tự duyệt danh sách.
    vector<NhanVien*> timKiem(const string& tuKhoa, bool theoChucVu) const;
};
