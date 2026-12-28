#include "EventPartnerCustomer.h"

EventPartnerCustomer::EventPartnerCustomer(
    const string& id, const string& p, const string& mail,
    const string& org, const string& addr, const string& eName,
    int days, int borrowed)
    : PartnerCustomer(id, p, mail, org, addr, borrowed) {
    eventName = eName;
    if (days > 0) eventDays = days;
    else eventDays = 1;
}

int EventPartnerCustomer::getRentalLimit(const Date&) const {
    return 40;
}

// calculateDiscount: Sự kiện từ 3 ngày giảm 25%, dưới 3 ngày giảm 15%
double EventPartnerCustomer::calculateDiscount(const Date&) const {
    if (eventDays >= 3) return 0.25;
    else return 0.15;
}

void EventPartnerCustomer::display() const {
    PartnerCustomer::display();
    cout << "Phân khúc: Sự kiện | Tên SK: " << eventName
         << " | Thời lượng: " << eventDays << " ngày\n";
}
