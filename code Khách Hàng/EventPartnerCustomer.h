#ifndef EVENT_PARTNER_CUSTOMER_H
#define EVENT_PARTNER_CUSTOMER_H

#include "PartnerCustomer.h"

// 2.3 Đối tác Sự kiện (EventPartnerCustomer):
//     Hạn mức 40 món | < 3 ngày: 15% | >= 3 ngày: 25%
class EventPartnerCustomer : public PartnerCustomer {
private:
    string eventName; // Tên sự kiện / chương trình
    int eventDays;    // Số ngày diễn ra sự kiện

public:
    EventPartnerCustomer(const string& id, const string& p, const string& mail,
                         const string& org, const string& addr, const string& eName,
                         int days, int borrowed = 0);

    int getRentalLimit(const Date& today) const override;
    double calculateDiscount(const Date& today) const override;
    void display() const override;
};

#endif
