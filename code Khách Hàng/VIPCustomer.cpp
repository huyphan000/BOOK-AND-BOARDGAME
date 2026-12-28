#include "VIPCustomer.h"

VIPCustomer::VIPCustomer(
    const string& id, const string& p, const string& mail,
    const string& name, const Date& d, const string& gen,
    const string& addr, const Date& expiry, double fee, int borrowed)
    : IndividualCustomer(id, p, mail, name, d, gen, addr, borrowed) {
    vipExpiry = expiry;
    if (fee >= 0) annualFee = fee;
    else annualFee = 120000.0;
}

// getExpiryDate: Lấy ngày hết hạn gói VIP (từ IRenewable)
Date VIPCustomer::getExpiryDate() const { return vipExpiry; }

// isExpired: Kiểm tra gói VIP đã hết hạn so với ngày today chưa
bool VIPCustomer::isExpired(const Date& today) const {
    return !vipExpiry.isOnOrAfter(today);
}

// renewExpiry: Gia hạn gói VIP (hạn mới phải sau hạn cũ)
bool VIPCustomer::renewExpiry(const Date& newExpiry) {
    if (vipExpiry.isOnOrAfter(newExpiry)) return false;
    vipExpiry = newExpiry;
    return true;
}

// getRentalLimit: VIP còn hạn mượn 10 món, hết hạn về 3 món
int VIPCustomer::getRentalLimit(const Date& today) const {
    if (!isExpired(today)) return 10;
    else return 3;
}

// calculateDiscount: VIP còn hạn giảm 25%, hết hạn 0%
double VIPCustomer::calculateDiscount(const Date& today) const {
    if (!isExpired(today)) return 0.25;
    else return 0.0;
}

// getBirthdayDiscount: Tháng sinh nhật giảm 35% (còn hạn) hoặc 25% (hết hạn)
double VIPCustomer::getBirthdayDiscount(const Date& today) const {
    if (!isExpired(today)) return 0.35;
    else return 0.25;
}

void VIPCustomer::display() const {
    IndividualCustomer::display();
    cout << "Phân khúc: VIP | Phí: " << (long long)annualFee
         << " VNĐ | Hạn VIP: ";
    vipExpiry.display();
    cout << "\n";
}
