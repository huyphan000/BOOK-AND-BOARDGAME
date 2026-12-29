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
    std::map<std::string, Product*> stockMap;
    std::map<std::string, int> reservedQuantity;

    ProductStatus docTrangThai(const std::string& s) const;
    bool chuaTuKhoa(const std::string& chuoi, const std::string& tuKhoa) const;
    double docPhiTreHan(const std::vector<std::string>& cot,
                        const std::vector<std::string>& header) const;

public:
    InventoryManager() = default;
    ~InventoryManager() override = default;

    bool registerProduct(Product* product);
    void registerProducts(const std::vector<Product*>& danhSach);
    Product* findProduct(const std::string& productID) const;
    bool checkStock(const std::string& productID, int requestedQty = 1) const;
    bool reserveStock(const std::string& productID, int qty);
    bool releaseStock(const std::string& productID, int qty);
    bool increaseStock(const std::string& productID, int qty);
    bool decreaseStock(const std::string& productID, int qty);

    int countByType(const std::string& productType) const;
    int getReservedCount(const std::string& productID) const;
    std::size_t getTotalTrackedProducts() const;

    bool docFileComicBooks(const std::string& tenFile,
                           std::vector<Product*>& danhSach,
                           bool taoThemMangaSet = true);
    bool docFileBoardGames(const std::string& tenFile,
                           std::vector<Product*>& danhSach);
    bool docTatCaSanPham(const std::string& fileComic,
                         const std::string& fileBoardGame,
                         std::vector<Product*>& danhSach,
                         bool taoThemMangaSet = true);
};

#endif
