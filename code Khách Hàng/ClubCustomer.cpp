#include "ClubCustomer.h"

ClubCustomer::ClubCustomer(
    const string& id, const string& p, const string& mail,
    const string& org, const string& addr, const string& type,
    int members, int borrowed)
    : PartnerCustomer(id, p, mail, org, addr, borrowed) {
    clubType = type;
    if (members > 0) memberCount = members;
    else memberCount = 1;
}

int ClubCustomer::getRentalLimit(const Date&) const { return 20; }

// calculateDiscount: Trên 40 thành viên giảm 20%, ngược lại giảm 15%
double ClubCustomer::calculateDiscount(const Date&) const {
    if (memberCount > 40) return 0.20;
    else return 0.15;
}

void ClubCustomer::display() const {
    PartnerCustomer::display();
    cout << "Phân khúc: Câu lạc bộ | Loại: " << clubType
         << " | Thành viên: " << memberCount << "\n";
}
