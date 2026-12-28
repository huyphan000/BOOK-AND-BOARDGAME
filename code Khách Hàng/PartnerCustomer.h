#ifndef PARTNER_CUSTOMER_H
#define PARTNER_CUSTOMER_H

#include "Customer.h"

// NHÁNH 2: ĐỐI TÁC / TỔ CHỨC (PartnerCustomer) - Kế thừa Customer
class PartnerCustomer : public Customer {
protected:
    string orgName; // Tên tổ chức / quán cafe / CLB / đơn vị sự kiện

public:
    PartnerCustomer(const string& id, const string& p, const string& mail,
                    const string& org, const string& addr, int borrowed = 0);

    string getName() const override;
    void display() const override;
};

#endif
