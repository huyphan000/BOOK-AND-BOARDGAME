#include "StudentCustomer.h"

StudentCustomer::StudentCustomer(
    const string& id, const string& p, const string& mail,
    const string& name, const Date& d, const string& gen,
    const string& addr, const string& sId, const string& school,
    const Date& expiry, int borrowed)
    : IndividualCustomer(id, p, mail, name, d, gen, addr, borrowed) {
    studentID = sId;
    schoolName = school;
    cardExpiry = expiry;
}

// getExpiryDate: Lấy ngày hết hạn thẻ HSSV (từ IRenewable)
Date StudentCustomer::getExpiryDate() const { return cardExpiry; }

// isExpired: Kiểm tra thẻ HSSV đã hết hạn so với ngày today chưa
bool StudentCustomer::isExpired(const Date& today) const {
    return !cardExpiry.isOnOrAfter(today);
}

// renewExpiry: Gia hạn thẻ HSSV (hạn mới phải sau hạn cũ)
bool StudentCustomer::renewExpiry(const Date& newExpiry) {
    if (cardExpiry.isOnOrAfter(newExpiry)) return false;
    cardExpiry = newExpiry;
    return true;
}

// getRentalLimit: Thẻ còn hạn mượn 5 món, hết hạn về 3 món
int StudentCustomer::getRentalLimit(const Date& today) const {
    if (!isExpired(today)) return 5;
    else return 3;
}

// calculateDiscount: Thẻ còn hạn giảm 15%, hết hạn 0%
double StudentCustomer::calculateDiscount(const Date& today) const {
    if (!isExpired(today)) return 0.15;
    else return 0.0;
}

// getBirthdayDiscount: Tháng sinh nhật giảm 30% (còn hạn) hoặc 25% (hết hạn)
double StudentCustomer::getBirthdayDiscount(const Date& today) const {
    if (!isExpired(today)) return 0.30;
    else return 0.25;
}

void StudentCustomer::display() const {
    IndividualCustomer::display();
    cout << "Phân khúc: HSSV | MSSV: " << studentID
         << " | Trường: " << schoolName << " | Hạn thẻ: ";
    cardExpiry.display();
    cout << "\n";
}
