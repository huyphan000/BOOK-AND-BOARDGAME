#include "Payment.h"

BankTransferPayment::BankTransferPayment(string id, string tid, double a,
    string bank, string reference,
    string account, double fee)
    : Payment(id, tid, a, fee),
    bankName(bank),
    transactionReference(reference),
    accountNumber(account) {
}

string BankTransferPayment::getBankName() const {
    return bankName;
}

string BankTransferPayment::getTransactionReference() const {
    return transactionReference;
}

string BankTransferPayment::getAccountNumber() const {
    return accountNumber;
}

bool BankTransferPayment::verifyBankTransfer() const {
    return !bankName.empty() &&
        !accountNumber.empty() &&
        checkReference();
}

bool BankTransferPayment::checkReference() const {
    return !transactionReference.empty();
}

PaymentResult BankTransferPayment::processPayment() {
    if (getStatus() == PAID) {
        return PaymentResult(false, "Giao dich da duoc thanh toan.");
    }

    if (getStatus() == REFUNDED) {
        return PaymentResult(false, "Giao dich da hoan tien.");
    }

    if (!verifyBankTransfer()) {
        return PaymentResult(false, "Thong tin chuyen khoan khong hop le.");
    }

    setStatus(PAID);

    return PaymentResult(true, "Xac nhan chuyen khoan thanh cong (mo phong).");
}

void BankTransferPayment::displayPayment() const {
    Payment::displayPayment();
    cout << "Ngan hang: " << bankName << endl;
    cout << "Ma tham chieu: " << transactionReference << endl;
    cout << "So tai khoan: " << accountNumber << endl;
}
