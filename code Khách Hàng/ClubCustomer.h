#ifndef CLUB_CUSTOMER_H
#define CLUB_CUSTOMER_H

#include "PartnerCustomer.h"

// 2.2 Câu lạc bộ (ClubCustomer):
//     Hạn mức 20 món | <= 40 thành viên: 15% | > 40 thành viên: 20%
class ClubCustomer : public PartnerCustomer {
private:
    string clubType; // Loại hình CLB (Trường học, Cộng đồng, ...)
    int memberCount; // Số lượng thành viên

public:
    ClubCustomer(const string& id, const string& p, const string& mail,
                 const string& org, const string& addr, const string& type,
                 int members, int borrowed = 0);

    int getRentalLimit(const Date& today) const override;
    double calculateDiscount(const Date& today) const override;
    void display() const override;
};

#endif
