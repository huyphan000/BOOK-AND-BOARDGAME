#include "Payment.h"

EWalletPayment::EWalletPayment(string id, string tid, double a,
    string provider, string wallet,
    string code, double fee)
    : Payment(id, tid, a, fee),
    walletProvider(provider),
    walletID(wallet),
    transactionCode(code) {
}

string EWalletPayment::getWalletProvider() const {
    return walletProvider;
}

string EWalletPayment::getWalletID() const {
    return walletID;
}

string EWalletPayment::getTransactionCode() const {
    return transactionCode;
}

bool EWalletPayment::verifyWallet() const {
    return !walletProvider.empty() && !walletID.empty();
}

bool EWalletPayment::confirmTransaction() const {
    return !transactionCode.empty();
}

PaymentResult EWalletPayment::processPayment() {
    if (getStatus() == PAID) {
        return PaymentResult(false, "Giao dich da duoc thanh toan.");
    }

    if (getStatus() == REFUNDED) {
        return PaymentResult(false, "Giao dich da hoan tien.");
    }

    if (!verifyWallet() || !confirmTransaction()) {
        return PaymentResult(false, "Thong tin vi dien tu khong hop le.");
    }

    setStatus(PAID);

    return PaymentResult(true, "Thanh toan vi dien tu thanh cong (mo phong).");
}

void EWalletPayment::displayPayment() const {
    Payment::displayPayment();
    cout << "Nha cung cap vi: " << walletProvider << endl;
    cout << "Tai khoan vi: " << walletID << endl;
    cout << "Ma giao dich vi: " << transactionCode << endl;
}
