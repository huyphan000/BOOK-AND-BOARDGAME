#ifndef VIP_CUSTOMER_H
#define VIP_CUSTOMER_H

#include "IndividualCustomer.h"
#include "IRenewable.h"

// 1.3 Khách VIP (VIPCustomer) - Đa kế thừa IndividualCustomer + IRenewable
//     VIP còn hạn: 10 món, giảm 25% (SN 35%) | VIP hết hạn: 3 món, giảm 0% (SN 25%)
class VIPCustomer : public IndividualCustomer, public IRenewable {
private:
    Date vipExpiry;   // Ngày hết hạn gói VIP
    double annualFee; // Phí duy trì VIP hằng năm

public:
    VIPCustomer(const string& id, const string& p, const string& mail,
                const string& name, const Date& d, const string& gen,
                const string& addr, const Date& expiry, double fee = 120000.0, int borrowed = 0);

    // Thực thi interface IRenewable
    Date getExpiryDate() const override;
    bool isExpired(const Date& today) const override;
    bool renewExpiry(const Date& newExpiry) override;

    int getRentalLimit(const Date& today) const override;
    double calculateDiscount(const Date& today) const override;
    double getBirthdayDiscount(const Date& today) const override;
    void display() const override;
};

#endif
