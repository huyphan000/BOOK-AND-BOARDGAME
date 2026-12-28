#include "Payment.h"

ZaloPayPayment::ZaloPayPayment(string id, string tid, double a,
    string account, string code)
    : EWalletPayment(id, tid, a, "ZaloPay", account, code),
    zaloPayStatus("PENDING") {
}

string ZaloPayPayment::getZaloPayAccount() const {
    return getWalletID();
}

string ZaloPayPayment::getZaloPayTransactionID() const {
    return getTransactionCode();
}

string ZaloPayPayment::getZaloPayStatus() const {
    return zaloPayStatus;
}

bool ZaloPayPayment::connectZaloPayAccount() const {
    return verifyWallet();
}

bool ZaloPayPayment::verifyZaloPayAccount() const {
    return connectZaloPayAccount();
}

bool ZaloPayPayment::confirmZaloPayTransaction() const {
    return confirmTransaction();
}

PaymentResult ZaloPayPayment::processPayment() {
    if (getStatus() == PAID) {
        return PaymentResult(false, "Giao dich da duoc thanh toan.");
    }

    if (getStatus() == REFUNDED) {
        return PaymentResult(false, "Giao dich da hoan tien.");
    }

    if (!verifyZaloPayAccount() || !confirmZaloPayTransaction()) {
        zaloPayStatus = "FAILED";
        return PaymentResult(false, "Thong tin giao dich ZaloPay khong hop le.");
    }

    setStatus(PAID);
    zaloPayStatus = "SUCCESS";

    return PaymentResult(true, "Thanh toan ZaloPay thanh cong (mo phong).");
}

void ZaloPayPayment::displayPayment() const {
    EWalletPayment::displayPayment();
    cout << "Trang thai ZaloPay: " << zaloPayStatus << endl;
}
