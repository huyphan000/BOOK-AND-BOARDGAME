#include "InventoryClerk.h"
#include "StaffUtils.h"

using namespace std;

using namespace staff_utils;

InventoryClerk::InventoryClerk(const string& name, const string& phone, const StaffDate& date,
                               double salary, StoreArea area)
    : Staff(name, phone, date, salary), area_(area) {
    validate(area);
    assignId("IC");
}

string InventoryClerk::getRole() const { return "Nhân viên kho (InventoryClerk)"; }

void InventoryClerk::display(ostream& os) const {
    os << "========== NHÂN VIÊN KHO (INVENTORY CLERK) ==========\n";
    Staff::display(os);
    os << "Khu vực      : " << toString(area_) << '\n'
       << "====================================================\n";
}
