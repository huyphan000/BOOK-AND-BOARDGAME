#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>

// =====================================================================
// TRANG THAI SAN PHAM (ENUM)
// =====================================================================
enum ProductStatus {
    AVAILABLE,
    OUT_OF_STOCK,
    DAMAGED
};

// =====================================================================
// 1. GIAO DIEN THUAN AO: IProductInfo
// =====================================================================
class IProductInfo {
public:
    virtual void display() const = 0;
    virtual std::string getProductType() const = 0;
    virtual std::string getSummaryInfo() const = 0;
    virtual ~IProductInfo() = default;
};

// =====================================================================
// 2. GIAO DIEN THUAN AO: IDiscountable
// =====================================================================
class IDiscountable {
public:
    virtual double getDiscountRate() const = 0;
    virtual double calculateDiscount(double soTien) const = 0;
    virtual double getFinalPrice(double soTien) const = 0;
    virtual ~IDiscountable() = default;
};

// =====================================================================
// 3. LOP CO SO TRUU TUONG TANG 1: Product
// =====================================================================
class Product : public IProductInfo {
private:
    std::string maSanPham;      // Dong goi kin (chi doc)
    ProductStatus trangThai;    // Tu dong bo theo ton kho

protected:
    std::string tenSanPham;
    double giaCoSo;
    int soLuongTon;
    double phiTreHanMoiNgay;
    double chiPhiDenBu;

public:
    Product(std::string ma, std::string ten, double gia, int soLuong,
            ProductStatus tt = AVAILABLE, double phiTreHan = 0.0, double phiDenBu = -1.0);

    std::string getProductID() const;
    std::string getName() const;
    double getPrice() const;
    double getBasePrice() const;
    int getQuantity() const;
    ProductStatus getStatus() const;
    double getLateFeePerDay() const;
    double getReplacementCost() const;

    bool setName(const std::string& ten);
    bool setPrice(double gia);
    bool setBasePrice(double gia);
    bool setQuantity(int soLuong);
    bool setLateFeePerDay(double phiTreHan);
    bool setReplacementCost(double phiDenBu);
    bool setStatus(ProductStatus tt);

    bool isAvailable(int soLuongYeuCau = 1) const;
    bool increaseStock(int soLuongTang);
    bool decreaseStock(int soLuongGiam);
    std::string getStatusText() const;

    void display() const override;
    std::string getSummaryInfo() const override;

    std::string getProductType() const override = 0;
    virtual double calculateRentalFee(int thoiLuong) const = 0;
    virtual double calculatePurchaseFee(int soLuong) const = 0;

    virtual ~Product();
};

#endif
