#ifndef CAFE_PARTNER_CUSTOMER_H
#define CAFE_PARTNER_CUSTOMER_H

#include "PartnerCustomer.h"

// 2.1 Đối tác Quán Cafe (CafePartnerCustomer):
//     Hạn mức 80 món | Hợp đồng < 6 tháng: 25% | >= 6 tháng: 35%
class CafePartnerCustomer : public PartnerCustomer {
private:
    int contractMonths; // Số tháng ký hợp đồng

public:
    CafePartnerCustomer(const string& id, const string& p, const string& mail,
                        const string& org, const string& addr, int months, int borrowed = 0);

    int getRentalLimit(const Date& today) const override;
    double calculateDiscount(const Date& today) const override;
    void display() const override;
};

#endif
