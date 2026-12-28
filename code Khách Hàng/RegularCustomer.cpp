#include "RegularCustomer.h"

RegularCustomer::RegularCustomer(
    const string& id, const string& p, const string& mail,
    const string& name, const Date& d, const string& gen,
    const string& addr, int borrowed)
    : IndividualCustomer(id, p, mail, name, d, gen, addr, borrowed) {}

int RegularCustomer::getRentalLimit(const Date&) const { return 3; }

double RegularCustomer::calculateDiscount(const Date&) const {
    return 0.0;
}

void RegularCustomer::display() const {
    IndividualCustomer::display();
    cout << "Phân khúc: Khách thường\n";
}
