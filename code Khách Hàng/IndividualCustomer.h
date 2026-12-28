#ifndef INDIVIDUAL_CUSTOMER_H
#define INDIVIDUAL_CUSTOMER_H

#include "Customer.h"

// NHÁNH 1: KHÁCH CÁ NHÂN (IndividualCustomer) - Kế thừa Customer
class IndividualCustomer : public Customer {
private:
    Date dob;      // Ngày sinh
    string gender; // Giới tính

protected:
    string fullName; // Họ và tên

public:
    IndividualCustomer(const string& id, const string& p, const string& mail,
                       const string& name, const Date& d, const string& gen,
                       const string& addr, int borrowed = 0);

    string getName() const override;

    virtual double getBirthdayDiscount(const Date& today) const; // Mức giảm tháng sinh nhật
    double getFinalDiscount(const Date& today) const override;
    void display() const override;
};

#endif
