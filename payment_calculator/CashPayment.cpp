#include "CashPayment.h"

CashPayment::CashPayment(string id, string tid, double a, double received, double fee)
    : Payment(id, tid, a, fee),
    receivedAmount(received >= 0 ? received : 0),
    changeAmount(0) {
}

double CashPayment::getReceivedAmount() const { return receivedAmount; }
double CashPayment::getChangeAmount() const { return changeAmount; }

bool CashPayment::verifyCashAmount() const {
    return receivedAmount >= getTotalAmount();
}

double CashPayment::calculateChange() {
    if (verifyCashAmount()) {
        changeAmount = receivedAmount - getTotalAmount();
    }
    else {
        changeAmount = 0;
    }
    return changeAmount;
}

PaymentResult CashPayment::processPayment() {
    if (getStatus() == PAID) return PaymentResult(false, "Giao dich da duoc thanh toan.");
    if (getStatus() == REFUNDED) return PaymentResult(false, "Giao dich da hoan tien.");
    if (!verifyCashAmount()) return PaymentResult(false, "So tien khach dua khong du.");

    calculateChange();
    setStatus(PAID);
    return PaymentResult(true, "Thanh toan tien mat thanh cong.");
}

void CashPayment::displayPayment() const {
    Payment::displayPayment();
    cout << "Tien khach dua: " << receivedAmount << " VND" << endl;
    cout << "Tien thua: " << changeAmount << " VND" << endl;
}