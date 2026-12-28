#ifndef REGULAR_CUSTOMER_H
#define REGULAR_CUSTOMER_H

#include "IndividualCustomer.h"

// 1.1 Khách thường (RegularCustomer): Hạn mức 3 món | Mặc định 0% | Tháng SN 25%
class RegularCustomer : public IndividualCustomer {
public:
    RegularCustomer(const string& id, const string& p, const string& mail,
                    const string& name, const Date& d, const string& gen,
                    const string& addr, int borrowed = 0);

    int getRentalLimit(const Date& today) const override;
    double calculateDiscount(const Date& today) const override;
    void display() const override;
};

#endif
