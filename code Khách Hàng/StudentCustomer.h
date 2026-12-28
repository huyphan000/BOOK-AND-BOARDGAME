#ifndef STUDENT_CUSTOMER_H
#define STUDENT_CUSTOMER_H

#include "IndividualCustomer.h"
#include "IRenewable.h"

// 1.2 Khách HSSV (StudentCustomer) - Đa kế thừa IndividualCustomer + IRenewable
//     Thẻ còn hạn: 5 món, giảm 15% (SN 30%) | Thẻ hết hạn: 3 món, giảm 0% (SN 25%)
class StudentCustomer : public IndividualCustomer, public IRenewable {
private:
    string studentID, schoolName; // MSSV và tên trường
    Date cardExpiry;              // Ngày hết hạn thẻ HSSV

public:
    StudentCustomer(const string& id, const string& p, const string& mail,
                    const string& name, const Date& d, const string& gen,
                    const string& addr, const string& sId, const string& school,
                    const Date& expiry, int borrowed = 0);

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
