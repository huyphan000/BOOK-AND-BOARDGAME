#include "IndividualCustomer.h"

IndividualCustomer::IndividualCustomer(
    const string& id, const string& p, const string& mail,
    const string& name, const Date& d, const string& gen,
    const string& addr, int borrowed)
    : Customer(id, p, mail, addr, borrowed) {
    dob = d;
    gender = gen;
    fullName = name;
}

string IndividualCustomer::getName() const { return fullName; }

// getBirthdayDiscount: Mức giảm tháng sinh nhật mặc định 25%
double IndividualCustomer::getBirthdayDiscount(const Date&) const {
    return 0.25;
}

// getFinalDiscount: Trùng tháng sinh nhật lấy mức giảm SN, ngược lại lấy mặc định
double IndividualCustomer::getFinalDiscount(const Date& today) const {
    if (dob.getMonth() == today.getMonth())
        return getBirthdayDiscount(today);
    return calculateDiscount(today);
}

void IndividualCustomer::display() const {
    Customer::display();
    cout << "Họ tên: " << fullName << " | Giới tính: " << gender
         << " | Ngày sinh: ";
    dob.display();
    cout << "\n";
}
