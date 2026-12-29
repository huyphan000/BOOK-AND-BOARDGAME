#include "SalesAssistant.h"
#include "StaffUtils.h"
#include <cmath>

using namespace std;

using namespace staff_utils;

SalesAssistant::SalesAssistant(const string& name, const string& phone, const StaffDate& date,
                               double salary, StoreArea area, double target)
    : Staff(name, phone, date, salary), area_(area), target_(target) {
    validate(area);
    if (!isfinite(target) || target < SALES_MIN_TARGET)
        throw StaffException("Chỉ tiêu doanh số tối thiểu là 1000000 VND");
    checkMoneyValue(target);
    assignId("SA");
}

string SalesAssistant::getRole() const { return "Nhân viên bán hàng (SalesAssistant)"; }

void SalesAssistant::display(ostream& os) const {
    os << "======== NHÂN VIÊN BÁN HÀNG (SALES ASSISTANT) ========\n";
    Staff::display(os);
    os << "Khu vực           : " << toString(area_) << '\n'
       << "Chỉ tiêu doanh số : " << formatMoney(target_) << '\n'
       << "=====================================================\n";
}
