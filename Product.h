#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>

// 1. Giao dien chuan hoa hien thi va dinh danh thong tin san pham
class IProductInfo {
public:
    virtual void display() const = 0;
    virtual std::string getProductType() const = 0;
    virtual std::string getSummaryInfo() const = 0;
    virtual ~IProductInfo() = default;
};

// 2. Giao dien chuan hoa chinh sach chiet khau / uu dai (ho tro Da ke thua)
class IDiscountable {
public:
    virtual double getDiscountRate() const = 0;
    virtual double calculateDiscount(double amount) const = 0;
    virtual double getFinalPrice(double amount) const = 0;
    virtual ~IDiscountable() = default;
};

enum ProductStatus {
    AVAILABLE,    // Dang kinh doanh / con hang trong kho
    OUT_OF_STOCK, // Tam het hang trong kho (quantity == 0)
    DAMAGED       // San pham bi hu hong / ngung phuc vu
};

// 3. Lop cha truu tuong Product (ke thua IProductInfo)
class Product : public IProductInfo {
private:
    std::string productID;
    ProductStatus status;

protected:
    std::string name;
    double basePrice;
    int quantity;
    double lateFeePerDay;
    double replacementCost;

public:
    Product(std::string id, std::string n, double price, int qty,
            ProductStatus s = AVAILABLE, double lateFee = 0.0,
            double replaceCost = -1.0);

    // Getter
    std::string getProductID() const;
    std::string getName() const;
    double getPrice() const;
    double getBasePrice() const;
    int getQuantity() const;
    ProductStatus getStatus() const;
    double getLateFeePerDay() const;
    double getReplacementCost() const;

    // Setter (kiem tra du lieu hop le)
    bool setName(const std::string& n);
    bool setPrice(double price);
    bool setBasePrice(double price);
    bool setQuantity(int qty);
    bool setLateFeePerDay(double fee);
    bool setReplacementCost(double cost);
    bool setStatus(ProductStatus s);

    // Nghiep vu ton kho & trang thai
    bool isAvailable(int requestedQty = 1) const;
    bool increaseStock(int amount);
    bool decreaseStock(int amount);
    std::string getStatusText() const;

    // Cai dat IProductInfo
    void display() const override;
    std::string getSummaryInfo() const override;

    // Ham thuan ao bat buoc lop con ghi de
    std::string getProductType() const override = 0;
    virtual double calculateRentalFee(int duration) const = 0;
    virtual double calculatePurchaseFee(int qty) const = 0;

    virtual ~Product();
};

#endif
