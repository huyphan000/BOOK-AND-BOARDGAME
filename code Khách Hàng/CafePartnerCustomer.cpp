#include "CafePartnerCustomer.h"

CafePartnerCustomer::CafePartnerCustomer(
    const string& id, const string& p, const string& mail,
    const string& org, const string& addr, int months, int borrowed)
    : PartnerCustomer(id, p, mail, org, addr, borrowed) {
    if (months > 0) contractMonths = months;
    else contractMonths = 1;
}

int CafePartnerCustomer::getRentalLimit(const Date&) const {
    return 80;
}

// calculateDiscount: Hợp đồng từ 6 tháng giảm 35%, dưới 6 tháng giảm 25%
double CafePartnerCustomer::calculateDiscount(const Date&) const {
    if (contractMonths >= 6) return 0.35;
    else return 0.25;
}

void CafePartnerCustomer::display() const {
    PartnerCustomer::display();
    cout << "Phân khúc: Quán Cafe | Hợp đồng: "
         << contractMonths << " tháng\n";
}
