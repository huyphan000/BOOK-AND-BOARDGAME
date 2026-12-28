#include "PartnerCustomer.h"

PartnerCustomer::PartnerCustomer(
    const string& id, const string& p, const string& mail,
    const string& org, const string& addr, int borrowed)
    : Customer(id, p, mail, addr, borrowed) {
    orgName = org;
}

string PartnerCustomer::getName() const { return orgName; }

void PartnerCustomer::display() const {
    Customer::display();
    cout << "Tổ chức: " << orgName << "\n";
}
