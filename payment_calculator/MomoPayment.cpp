#include "MomoPayment.h"

MomoPayment::MomoPayment(string id, string tid, double a,
    string account, string code, double fee)
    : EWalletPayment(id, tid, a, "MoMo", account, code, fee),
    momoStatus("READY") {
}

string MomoPayment::getMomoStatus() const { return momoStatus; }

bool MomoPayment::verifyMomoAccount() const {
    return verifyWallet();
}

PaymentResult MomoPayment::processPayment() {
    if (getStatus() == PAID) return PaymentResult(false, "Giao dich da duoc thanh toan.");
    if (getStatus() == REFUNDED) return PaymentResult(false, "Giao dich da hoan tien.");
    if (!confirmTransaction()) {
        momoStatus = "FAILED";
        return PaymentResult(false, "Xac thuc vi MoMo that bai.");
    }

    momoStatus = "SUCCESS";
    setStatus(PAID);
    return PaymentResult(true, "Thanh toan qua vi MoMo thanh cong.");
}

void MomoPayment::displayPayment() const {
    EWalletPayment::displayPayment();
    cout << "Trang thai MoMo: " << momoStatus << endl;
}