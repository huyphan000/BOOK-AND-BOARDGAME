#include "StoreManager.h"

using namespace std;

StoreManager::StoreManager(const string& name, const string& phone, const StaffDate& date,
                           double salary) : Staff(name, phone, date, salary) {
    assignId("SM");
}

string StoreManager::getRole() const { return "Quản lý cửa hàng (StoreManager)"; }

void StoreManager::display(ostream& os) const {
    os << "========== QUẢN LÝ CỬA HÀNG (STORE MANAGER) ==========\n";
    Staff::display(os);
    os << "=====================================================\n";
}
