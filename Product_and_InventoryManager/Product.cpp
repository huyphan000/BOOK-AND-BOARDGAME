#include "Product.h"
#include <iostream>

using namespace std;

Product::Product(string id, string n, double price, int qty,
                 ProductStatus s, double lateFee, double replaceCost) {
    productID = id;
    name = n.empty() ? "Chua dat ten" : n;
    basePrice = (price >= 0.0) ? price : 0.0;
    quantity = (qty >= 0) ? qty : 0;
    lateFeePerDay = (lateFee >= 0.0) ? lateFee : 0.0;
    replacementCost = (replaceCost >= 0.0) ? replaceCost : basePrice;

    if (s == DAMAGED) {
        status = DAMAGED;
    } else {
        status = (quantity > 0) ? AVAILABLE : OUT_OF_STOCK;
    }
}

string Product::getProductID() const { return productID; }
string Product::getName() const { return name; }
double Product::getPrice() const { return basePrice; }
double Product::getBasePrice() const { return basePrice; }
int Product::getQuantity() const { return quantity; }
ProductStatus Product::getStatus() const { return status; }
double Product::getLateFeePerDay() const { return lateFeePerDay; }
double Product::getReplacementCost() const { return replacementCost; }

bool Product::setName(const string& n) {
    if (n.empty()) return false;
    name = n;
    return true;
}

bool Product::setPrice(double price) {
    if (price < 0.0) return false;
    basePrice = price;
    return true;
}

bool Product::setBasePrice(double price) {
    return setPrice(price);
}

bool Product::setQuantity(int qty) {
    if (qty < 0) return false;
    quantity = qty;
    if (status != DAMAGED) {
        status = (quantity > 0) ? AVAILABLE : OUT_OF_STOCK;
    }
    return true;
}

bool Product::setLateFeePerDay(double fee) {
    if (fee < 0.0) return false;
    lateFeePerDay = fee;
    return true;
}

bool Product::setReplacementCost(double cost) {
    if (cost < 0.0) return false;
    replacementCost = cost;
    return true;
}

bool Product::setStatus(ProductStatus s) {
    if (s == AVAILABLE && quantity <= 0) {
        status = OUT_OF_STOCK;
        return false;
    }
    status = s;
    return true;
}

bool Product::isAvailable(int requestedQty) const {
    if (requestedQty <= 0) return false;
    return (status != DAMAGED) && (quantity >= requestedQty);
}

bool Product::increaseStock(int amount) {
    if (amount <= 0) return false;
    quantity += amount;
    if (status == OUT_OF_STOCK) {
        status = AVAILABLE;
    }
    return true;
}

bool Product::decreaseStock(int amount) {
    if (amount <= 0 || status == DAMAGED || quantity < amount) {
        return false;
    }
    quantity -= amount;
    if (quantity == 0) {
        status = OUT_OF_STOCK;
    }
    return true;
}

string Product::getStatusText() const {
    if (status == AVAILABLE) return "AVAILABLE";
    if (status == OUT_OF_STOCK) return "OUT_OF_STOCK";
    return "DAMAGED";
}

void Product::display() const {
    cout << " Loai san pham: " << getProductType() << endl;
    cout << " Ma san pham: " << productID << " | Ten: " << name << endl;
    cout << " Gia co so: " << basePrice << " VND | So luong ton: " << quantity
         << " | Trang thai: " << getStatusText() << endl;
    cout << " Phi tre han/ngay: " << lateFeePerDay
         << " VND | Chi phi den bu: " << replacementCost << " VND" << endl;
}

string Product::getSummaryInfo() const {
    return "[" + productID + "] " + name + " (" + getProductType() + " - " + getStatusText() + ")";
}

Product::~Product() {}
