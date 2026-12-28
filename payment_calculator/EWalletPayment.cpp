#include "EWalletPayment.h"

EWalletPayment::EWalletPayment(string id, string tid, double a,
    string provider, string wid, string code, double fee)
    : Payment(id, tid, a, fee),
    walletProvider(provider), walletID(wid), transactionCode(code) {
}

string EWalletPayment::getWalletProvider() const { return walletProvider; }
string EWalletPayment::getWalletID() const { return walletID; }
string EWalletPayment::getTransactionCode() const { return transactionCode; }

bool EWalletPayment::verifyWallet() const {
    return !walletProvider.empty() && !walletID.empty();
}

bool EWalletPayment::confirmTransaction() const {
    return verifyWallet() && !transactionCode.empty();
}

PaymentResult EWalletPayment::processPayment() {
    if (getStatus() == PAID) return PaymentResult(false, "Giao dich da duoc thanh toan.");
    if (getStatus() == REFUNDED) return PaymentResult(false, "Giao dich da hoan tien.");
    if (!confirmTransaction()) return PaymentResult(false, "Thong tin vi dien tu khong hop le.");

    setStatus(PAID);
    return PaymentResult(true, "Thanh toan qua vi dien tu thanh cong.");
}

void EWalletPayment::displayPayment() const {
    Payment::displayPayment();
    cout << "Nha cung cap vi: " << walletProvider << endl;
    cout << "Tai khoan vi: " << walletID << endl;
    cout << "Ma giao dich vi: " << transactionCode << endl;
}