#include "ZaloPayPayment.h"

ZaloPayPayment::ZaloPayPayment(string id, string tid, double a,
    string account, string code, double fee)
    : EWalletPayment(id, tid, a, "ZaloPay", account, code, fee),
    zaloPayStatus("READY") {
}

string ZaloPayPayment::getZaloPayStatus() const { return zaloPayStatus; }

bool ZaloPayPayment::verifyZaloPayAccount() const {
    return verifyWallet();
}

PaymentResult ZaloPayPayment::processPayment() {
    if (getStatus() == PAID) return PaymentResult(false, "Giao dich da duoc thanh toan.");
    if (getStatus() == REFUNDED) return PaymentResult(false, "Giao dich da hoan tien.");
    if (!confirmTransaction()) {
        zaloPayStatus = "FAILED";
        return PaymentResult(false, "Xac thuc vi ZaloPay that bai.");
    }

    zaloPayStatus = "SUCCESS";
    setStatus(PAID);
    return PaymentResult(true, "Thanh toan qua vi ZaloPay thanh cong.");
}

void ZaloPayPayment::displayPayment() const {
    EWalletPayment::displayPayment();
    cout << "Trang thai ZaloPay: " << zaloPayStatus << endl;
}