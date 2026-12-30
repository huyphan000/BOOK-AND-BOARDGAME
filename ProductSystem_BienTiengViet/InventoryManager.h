#ifndef INVENTORY_MANAGER_H
#define INVENTORY_MANAGER_H

#include <cstddef>
#include <map>
#include <string>
#include <vector>
#include "CSVReader.h"
#include "ProductTypes.h"

// 18. InventoryManager (lop thu 19 tinh ca CSVReader)
class InventoryManager : public CSVReader {
private:
    std::map<std::string, Product*> bangTonKho;
    std::map<std::string, int> bangGiuCho;

    ProductStatus docTrangThai(const std::string& chuoi) const;
    bool chuaTuKhoa(const std::string& chuoi, const std::string& tuKhoa) const;
    double docPhiTreHan(const std::vector<std::string>& cacCot,
                        const std::vector<std::string>& tieuDeCot) const;

public:
    InventoryManager() = default;
    ~InventoryManager() override = default;

    bool registerProduct(Product* sanPham);
    void registerProducts(const std::vector<Product*>& danhSach);
    Product* findProduct(const std::string& maSanPham) const;
    bool checkStock(const std::string& maSanPham, int soLuongYeuCau = 1) const;
    bool reserveStock(const std::string& maSanPham, int soLuong);
    bool releaseStock(const std::string& maSanPham, int soLuong);
    bool increaseStock(const std::string& maSanPham, int soLuong);
    bool decreaseStock(const std::string& maSanPham, int soLuong);

    int countByType(const std::string& loaiSanPham) const;
    int getReservedCount(const std::string& maSanPham) const;
    std::size_t getTotalTrackedProducts() const;

    bool docFileComicBooks(const std::string& tenTep,
                           std::vector<Product*>& danhSach,
                           bool taoThemMangaSet = true);
    bool docFileBoardGames(const std::string& tenTep,
                           std::vector<Product*>& danhSach);
    bool docTatCaSanPham(const std::string& tepTruyen,
                         const std::string& tepTroChoi,
                         std::vector<Product*>& danhSach,
                         bool taoThemMangaSet = true);
};

#endif
