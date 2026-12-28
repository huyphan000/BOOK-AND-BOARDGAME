#include "CashAtCounter.h"

CashAtCounter::CashAtCounter(string id, string tid, double a, double received,
    string cid, string sid, string cashier, double fee)
    : CashPayment(id, tid, a, received, fee),
    counterID(cid), staffID(sid), cashierName(cashier) {
}

string CashAtCounter::getCounterID() const { return counterID; }
string CashAtCounter::getStaffID() const { return staffID; }
string CashAtCounter::getCashierName() const { return cashierName; }
void CashAtCounter::setCashierName(string name) { cashierName = name; }

PaymentResult CashAtCounter::processPayment() {
    if (counterID.empty() || staffID.empty() || cashierName.empty()) {
        return PaymentResult(false, "Thong tin quay / thu ngan khong hop le.");
    }
    return CashPayment::processPayment();
}

void CashAtCounter::displayPayment() const {
    CashPayment::displayPayment();
    cout << "Ma quay: " << counterID << endl;
    cout << "Ma nhan vien: " << staffID << endl;
    cout << "Thu ngan: " << cashierName << endl;
}