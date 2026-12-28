#include "Payment.h"

MomoPayment::MomoPayment(string id, string tid, double a,
    string account, string code)
    : EWalletPayment(id, tid, a, "MoMo", account, code),
    momoStatus("PENDING") {
}

string MomoPayment::getMomoAccount() const {
    return getWalletID();
}

string MomoPayment::getMomoTransactionID() const {
    return getTransactionCode();
}

string MomoPayment::getMomoStatus() const {
    return momoStatus;
}

bool MomoPayment::connectMomoAccount() const {
    return verifyWallet();
}

bool MomoPayment::verifyMomoAccount() const {
    return connectMomoAccount();
}

bool MomoPayment::confirmMomoTransaction() const {
    return confirmTransaction();
}

PaymentResult MomoPayment::processPayment() {
    if (getStatus() == PAID) {
        return PaymentResult(false, "Giao dich da duoc thanh toan.");
    }

    if (getStatus() == REFUNDED) {
        return PaymentResult(false, "Giao dich da hoan tien.");
    }

    if (!verifyMomoAccount() || !confirmMomoTransaction()) {
        momoStatus = "FAILED";
        return PaymentResult(false, "Thong tin giao dich MoMo khong hop le.");
    }

    setStatus(PAID);
    momoStatus = "SUCCESS";

    return PaymentResult(true, "Thanh toan MoMo thanh cong (mo phong).");
}

void MomoPayment::displayPayment() const {
    EWalletPayment::displayPayment();
    cout << "Trang thai MoMo: " << momoStatus << endl;
}
