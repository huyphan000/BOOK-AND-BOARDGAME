#include "Product.h"
#include <iostream>

using namespace std;

Product::Product(string ma, string ten, double gia, int soLuong,
                 ProductStatus tt, double phiTreHan, double phiDenBu) {
    maSanPham = ma;
    tenSanPham = ten.empty() ? "Chua dat ten" : ten;
    giaCoSo = (gia >= 0.0) ? gia : 0.0;
    soLuongTon = (soLuong >= 0) ? soLuong : 0;
    phiTreHanMoiNgay = (phiTreHan >= 0.0) ? phiTreHan : 0.0;
    chiPhiDenBu = (phiDenBu >= 0.0) ? phiDenBu : giaCoSo;

    if (tt == DAMAGED) {
        trangThai = DAMAGED;
    } else {
        trangThai = (soLuongTon > 0) ? AVAILABLE : OUT_OF_STOCK;
    }
}

string Product::getProductID() const { return maSanPham; }
string Product::getName() const { return tenSanPham; }
double Product::getPrice() const { return giaCoSo; }
double Product::getBasePrice() const { return giaCoSo; }
int Product::getQuantity() const { return soLuongTon; }
ProductStatus Product::getStatus() const { return trangThai; }
double Product::getLateFeePerDay() const { return phiTreHanMoiNgay; }
double Product::getReplacementCost() const { return chiPhiDenBu; }

bool Product::setName(const string& ten) {
    if (ten.empty()) return false;
    tenSanPham = ten;
    return true;
}

bool Product::setPrice(double gia) {
    if (gia < 0.0) return false;
    giaCoSo = gia;
    return true;
}

bool Product::setBasePrice(double gia) {
    return setPrice(gia);
}

bool Product::setQuantity(int soLuong) {
    if (soLuong < 0) return false;
    soLuongTon = soLuong;
    if (trangThai != DAMAGED) {
        trangThai = (soLuongTon > 0) ? AVAILABLE : OUT_OF_STOCK;
    }
    return true;
}

bool Product::setLateFeePerDay(double phiTreHan) {
    if (phiTreHan < 0.0) return false;
    phiTreHanMoiNgay = phiTreHan;
    return true;
}

bool Product::setReplacementCost(double phiDenBu) {
    if (phiDenBu < 0.0) return false;
    chiPhiDenBu = phiDenBu;
    return true;
}

bool Product::setStatus(ProductStatus tt) {
    if (tt == AVAILABLE && soLuongTon <= 0) {
        trangThai = OUT_OF_STOCK;
        return false;
    }
    trangThai = tt;
    return true;
}

bool Product::isAvailable(int soLuongYeuCau) const {
    if (soLuongYeuCau <= 0) return false;
    return (trangThai != DAMAGED) && (soLuongTon >= soLuongYeuCau);
}

bool Product::increaseStock(int soLuongTang) {
    if (soLuongTang <= 0) return false;
    soLuongTon += soLuongTang;
    if (trangThai == OUT_OF_STOCK) {
        trangThai = AVAILABLE;
    }
    return true;
}

bool Product::decreaseStock(int soLuongGiam) {
    if (soLuongGiam <= 0 || trangThai == DAMAGED || soLuongTon < soLuongGiam) {
        return false;
    }
    soLuongTon -= soLuongGiam;
    if (soLuongTon == 0) {
        trangThai = OUT_OF_STOCK;
    }
    return true;
}

string Product::getStatusText() const {
    if (trangThai == AVAILABLE) return "AVAILABLE";
    if (trangThai == OUT_OF_STOCK) return "OUT_OF_STOCK";
    return "DAMAGED";
}

void Product::display() const {
    cout << " Loai san pham: " << getProductType() << endl;
    cout << " Ma san pham: " << maSanPham << " | Ten: " << tenSanPham << endl;
    cout << " Gia co so: " << giaCoSo << " VND | So luong ton: " << soLuongTon
         << " | Trang thai: " << getStatusText() << endl;
    cout << " Phi tre han/ngay: " << phiTreHanMoiNgay
         << " VND | Chi phi den bu: " << chiPhiDenBu << " VND" << endl;
}

string Product::getSummaryInfo() const {
    return "[" + maSanPham + "] " + tenSanPham + " (" + getProductType() + " - " + getStatusText() + ")";
}

Product::~Product() {}
