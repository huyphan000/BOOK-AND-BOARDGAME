#include "Cashier.h"
#include "StaffUtils.h"

using namespace std;

using namespace staff_utils;

Cashier::Cashier(const string& name, const string& phone, const StaffDate& date,
                 double salary, int counter, ShiftType shift)
    : Staff(name, phone, date, salary), counter_(counter), shift_(shift) {
    if (counter < 1 || counter > CASHIER_MAX_COUNTER)
        throw StaffException("Số quầy phải từ 1 đến 10");
    validate(shift);
    assignId("CA");
}

string Cashier::getRole() const { return "Thu ngân (Cashier)"; }

void Cashier::display(ostream& os) const {
    os << "=============== THU NGÂN (CASHIER) ===============\n";
    // [OOP] Kế thừa: dùng lại hàm của lớp cha trước khi in số quầy và ca làm riêng.
    Staff::display(os);
    os << "Quầy số      : " << counter_ << '\n'
       << "Ca làm việc  : " << toString(shift_) << '\n'
       << "==================================================\n";
}
