#include "InventoryManager.h"
#include <algorithm>
#include <cctype>

using namespace std;

ProductStatus InventoryManager::docTrangThai(const string& chuoi) const {
    if (chuaTuKhoa(chuoi, "DAMAGED") || chuaTuKhoa(chuoi, "HONG")) {
        return DAMAGED;
    }
    if (chuaTuKhoa(chuoi, "OUT_OF_STOCK") || chuaTuKhoa(chuoi, "HET")) {
        return OUT_OF_STOCK;
    }
    return AVAILABLE;
}

bool InventoryManager::chuaTuKhoa(const string& chuoi, const string& tuKhoa) const {
    string chuoiThuong;
    chuoiThuong.reserve(chuoi.size());
    for (unsigned char kyTu : chuoi) {
        chuoiThuong.push_back(static_cast<char>(tolower(kyTu)));
    }
    string tuKhoaThuong;
    tuKhoaThuong.reserve(tuKhoa.size());
    for (unsigned char kyTu : tuKhoa) {
        tuKhoaThuong.push_back(static_cast<char>(tolower(kyTu)));
    }
    return chuoiThuong.find(tuKhoaThuong) != string::npos;
}

double InventoryManager::docPhiTreHan(const vector<string>& cacCot,
                                      const vector<string>& tieuDeCot) const {
    string giaTri = layGiaTri(cacCot, tieuDeCot, "lateFeePerDay");
    if (giaTri.empty()) giaTri = layGiaTri(cacCot, tieuDeCot, "late_fee");
    if (giaTri.empty()) giaTri = layGiaTri(cacCot, tieuDeCot, "phi_tre_han");
    return docSoThuc(giaTri, 0.0);
}

bool InventoryManager::registerProduct(Product* sanPham) {
    if (sanPham == nullptr || sanPham->getProductID().empty()) {
        return false;
    }
    bangTonKho[sanPham->getProductID()] = sanPham;
    if (bangGiuCho.find(sanPham->getProductID()) == bangGiuCho.end()) {
        bangGiuCho[sanPham->getProductID()] = 0;
    }
    return true;
}

void InventoryManager::registerProducts(const vector<Product*>& danhSach) {
    for (Product* sanPham : danhSach) {
        registerProduct(sanPham);
    }
}

Product* InventoryManager::findProduct(const string& maSanPham) const {
    auto boLap = bangTonKho.find(maSanPham);
    if (boLap == bangTonKho.end()) {
        return nullptr;
    }
    return boLap->second;
}

bool InventoryManager::checkStock(const string& maSanPham, int soLuongYeuCau) const {
    Product* sanPham = findProduct(maSanPham);
    if (sanPham == nullptr) return false;
    return sanPham->isAvailable(soLuongYeuCau);
}

bool InventoryManager::reserveStock(const string& maSanPham, int soLuong) {
    Product* sanPham = findProduct(maSanPham);
    if (sanPham == nullptr || soLuong <= 0) return false;
    if (!sanPham->decreaseStock(soLuong)) return false;
    bangGiuCho[maSanPham] += soLuong;
    return true;
}

bool InventoryManager::releaseStock(const string& maSanPham, int soLuong) {
    Product* sanPham = findProduct(maSanPham);
    if (sanPham == nullptr || soLuong <= 0) return false;
    int dangGiu = getReservedCount(maSanPham);
    if (dangGiu < soLuong) return false;
    if (!sanPham->increaseStock(soLuong)) return false;
    bangGiuCho[maSanPham] = dangGiu - soLuong;
    return true;
}

bool InventoryManager::increaseStock(const string& maSanPham, int soLuong) {
    Product* sanPham = findProduct(maSanPham);
    if (sanPham == nullptr) return false;
    return sanPham->increaseStock(soLuong);
}

bool InventoryManager::decreaseStock(const string& maSanPham, int soLuong) {
    Product* sanPham = findProduct(maSanPham);
    if (sanPham == nullptr) return false;
    return sanPham->decreaseStock(soLuong);
}

int InventoryManager::countByType(const string& loaiSanPham) const {
    int boDem = 0;
    for (const auto& muc : bangTonKho) {
        if (muc.second != nullptr && muc.second->getProductType() == loaiSanPham) {
            ++boDem;
        }
    }
    return boDem;
}

int InventoryManager::getReservedCount(const string& maSanPham) const {
    auto boLap = bangGiuCho.find(maSanPham);
    if (boLap == bangGiuCho.end()) return 0;
    return boLap->second;
}

size_t InventoryManager::getTotalTrackedProducts() const {
    return bangTonKho.size();
}

bool InventoryManager::docFileComicBooks(const string& tenTep,
                                         vector<Product*>& danhSach,
                                         bool taoThemMangaSet) {
    vector<string> tieuDeCot;
    vector<vector<string>> cacDong;
    if (!docToanBoCSV(tenTep, tieuDeCot, cacDong)) {
        return false;
    }

    struct NhomBoTruyen {
        string tacGia;
        string nhaXuatBan;
        string theLoai;
        int soTap = 0;
        double tongGiaMua = 0.0;
        double tongGiaThue = 0.0;
        int tonNhoNhat = 999999;
    };
    map<string, NhomBoTruyen> bangBoTruyen;

    int soThuTu = 1;
    for (const vector<string>& cacCot : cacDong) {
        string ma = layGiaTri(cacCot, tieuDeCot, "id");
        if (ma.empty()) ma = layGiaTri(cacCot, tieuDeCot, "productID");
        if (ma.empty()) ma = "CB_CSV_" + to_string(soThuTu);

        string ten = layGiaTri(cacCot, tieuDeCot, "name");
        if (ten.empty()) ten = layGiaTri(cacCot, tieuDeCot, "title");

        string tacGia = layGiaTri(cacCot, tieuDeCot, "author");
        string nhaXuatBan = layGiaTri(cacCot, tieuDeCot, "publisher");
        string theLoai = layGiaTri(cacCot, tieuDeCot, "genre");
        int tap = docSo(layGiaTri(cacCot, tieuDeCot, "volume"), 1);
        int soLuong = docSo(layGiaTri(cacCot, tieuDeCot, "quantity"), 1);
        double giaMua = docSoThuc(layGiaTri(cacCot, tieuDeCot, "purchasePrice"),
                                  docSoThuc(layGiaTri(cacCot, tieuDeCot, "price"), 30000.0));
        double giaThue = docSoThuc(layGiaTri(cacCot, tieuDeCot, "rentalPrice"), giaMua * 0.15);
        ProductStatus tt = docTrangThai(layGiaTri(cacCot, tieuDeCot, "status"));
        double phiTreHan = docPhiTreHan(cacCot, tieuDeCot);
        string maAnBan = layGiaTri(cacCot, tieuDeCot, "editionCode");

        bool laBanDacBiet = !maAnBan.empty() || giaMua >= 75000.0 ||
                            chuaTuKhoa(ten, "deluxe") || chuaTuKhoa(ten, "limited") ||
                            chuaTuKhoa(ten, "special") || chuaTuKhoa(ten, "collector");

        Product* sanPhamMoi = nullptr;
        if (laBanDacBiet) {
            if (maAnBan.empty()) maAnBan = "COL-" + to_string(soThuTu);
            sanPhamMoi = new CollectorComic(
                ma, ten, soLuong, tt, tacGia, nhaXuatBan, theLoai,
                tap, giaThue, giaMua, maAnBan, giaMua * 0.5, 0.10, phiTreHan, giaMua);
        } else {
            bool laTaiBan = chuaTuKhoa(ten, "tai ban") || chuaTuKhoa(ten, "reprint");
            sanPhamMoi = new StandardComic(
                ma, ten, soLuong, tt, tacGia, nhaXuatBan, theLoai,
                tap, giaThue, giaMua, laTaiBan, phiTreHan, giaMua);
        }

        danhSach.push_back(sanPhamMoi);
        registerProduct(sanPhamMoi);

        string tenBo = layGiaTri(cacCot, tieuDeCot, "series");
        if (tenBo.empty()) {
            size_t viTriGach = ten.find(" - ");
            if (viTriGach != string::npos) tenBo = catKhoangTrang(ten.substr(0, viTriGach));
        }
        if (!tenBo.empty()) {
            NhomBoTruyen& nhom = bangBoTruyen[tenBo];
            nhom.tacGia = tacGia;
            nhom.nhaXuatBan = nhaXuatBan;
            nhom.theLoai = theLoai;
            nhom.soTap += 1;
            nhom.tongGiaMua += giaMua;
            nhom.tongGiaThue += giaThue;
            nhom.tonNhoNhat = min(nhom.tonNhoNhat, soLuong);
        }
        ++soThuTu;
    }

    if (taoThemMangaSet) {
        int thuTuBo = 1;
        for (const auto& muc : bangBoTruyen) {
            if (muc.second.soTap >= 2) {
                string maBo = "MS_CSV_" + to_string(thuTuBo++);
                int tonBo = (muc.second.tonNhoNhat > 0) ? muc.second.tonNhoNhat : 1;
                Product* boTruyen = new MangaSet(
                    maBo, "Bo " + muc.first, muc.second.tongGiaMua, tonBo, AVAILABLE,
                    muc.second.tacGia, muc.second.nhaXuatBan, muc.second.theLoai,
                    muc.second.soTap, 0.15, muc.second.tongGiaThue, 5000.0, muc.second.tongGiaMua);
                danhSach.push_back(boTruyen);
                registerProduct(boTruyen);
            }
        }
    }
    return true;
}

bool InventoryManager::docFileBoardGames(const string& tenTep, vector<Product*>& danhSach) {
    vector<string> tieuDeCot;
    vector<vector<string>> cacDong;
    if (!docToanBoCSV(tenTep, tieuDeCot, cacDong)) {
        return false;
    }

    int soThuTu = 1;
    for (const vector<string>& cacCot : cacDong) {
        string ma = layGiaTri(cacCot, tieuDeCot, "id");
        if (ma.empty()) ma = layGiaTri(cacCot, tieuDeCot, "productID");
        if (ma.empty()) ma = "BG_CSV_" + to_string(soThuTu);

        string ten = layGiaTri(cacCot, tieuDeCot, "name");
        if (ten.empty()) ten = layGiaTri(cacCot, tieuDeCot, "title");

        string nph = layGiaTri(cacCot, tieuDeCot, "publisher");
        string phanLoai = layGiaTri(cacCot, tieuDeCot, "category");
        if (phanLoai.empty()) phanLoai = layGiaTri(cacCot, tieuDeCot, "genre");

        int nguoiMin = docSo(layGiaTri(cacCot, tieuDeCot, "minPlayers"), 2);
        int nguoiMax = docSo(layGiaTri(cacCot, tieuDeCot, "maxPlayers"), 4);
        int phutChoi = docSo(layGiaTri(cacCot, tieuDeCot, "playTime"), 45);
        int tuoiMin = docSo(layGiaTri(cacCot, tieuDeCot, "minAge"), 8);
        int soLuong = docSo(layGiaTri(cacCot, tieuDeCot, "quantity"), 2);
        int doKhoDoc = docSo(layGiaTri(cacCot, tieuDeCot, "complexity"), 2);
        double giaGio = docSoThuc(layGiaTri(cacCot, tieuDeCot, "hourlyRate"),
                                  docSoThuc(layGiaTri(cacCot, tieuDeCot, "price"), 30000.0));
        ProductStatus tt = docTrangThai(layGiaTri(cacCot, tieuDeCot, "status"));
        double phiTreHan = docPhiTreHan(cacCot, tieuDeCot);

        Product* sanPhamMoi = nullptr;
        if (chuaTuKhoa(phanLoai, "card") || chuaTuKhoa(phanLoai, "the bai") || chuaTuKhoa(ten, "uno")) {
            int soLa = docSo(layGiaTri(cacCot, tieuDeCot, "cardCount"), 100);
            sanPhamMoi = new CardGame(
                ma, ten, soLuong, tt, nph, nguoiMin, nguoiMax, phutChoi, tuoiMin,
                soLa, phanLoai.empty() ? "The bai" : phanLoai, giaGio, phiTreHan, giaGio * 15.0);
        } else if (chuaTuKhoa(phanLoai, "party") || chuaTuKhoa(phanLoai, "tiec") ||
                   chuaTuKhoa(phanLoai, "an vai") || nguoiMax >= 8) {
            sanPhamMoi = new PartyBoardGame(
                ma, ten, soLuong, tt, nph, nguoiMin, nguoiMax, phutChoi, tuoiMin,
                giaGio, true, 0.15, phiTreHan, giaGio * 20.0);
        } else if (chuaTuKhoa(phanLoai, "strategy") || chuaTuKhoa(phanLoai, "chien luoc") || doKhoDoc >= 3) {
            sanPhamMoi = new StrategyBoardGame(
                ma, ten, soLuong, tt, nph, nguoiMin, nguoiMax, phutChoi, tuoiMin,
                giaGio, doKhoDoc, 20000.0, phiTreHan, giaGio * 30.0);
        } else {
            sanPhamMoi = new BoardGame(
                ma, ten, soLuong, tt, nph, nguoiMin, nguoiMax, phutChoi, tuoiMin,
                giaGio, phiTreHan, giaGio * 20.0);
        }

        danhSach.push_back(sanPhamMoi);
        registerProduct(sanPhamMoi);
        ++soThuTu;
    }
    return true;
}

bool InventoryManager::docTatCaSanPham(const string& tepTruyen,
                                       const string& tepTroChoi,
                                       vector<Product*>& danhSach,
                                       bool taoThemMangaSet) {
    bool docTruyenOk = docFileComicBooks(tepTruyen, danhSach, taoThemMangaSet);
    bool docTroChoiOk = docFileBoardGames(tepTroChoi, danhSach);
    return docTruyenOk && docTroChoiOk;
}
