#include "QRBankTransfer.h"

QRBankTransfer::QRBankTransfer(string id, string tid, double a,
    string bank, string reference, string account,
    string qr, string content, double fee)
    : BankTransferPayment(id, tid, a, bank, reference, account, fee),
    QRcode(qr), transferContent(content) {
}

string QRBankTransfer::getQRCode() const { return QRcode; }
string QRBankTransfer::getTransferContent() const { return transferContent; }

string QRBankTransfer::generateQRCode() {
    QRcode = "QR|" + bankName + "|" + accountNumber + "|" + to_string((long long)getTotalAmount());
    return QRcode;
}

bool QRBankTransfer::verifyQRTransaction() const {
    return verifyBankTransfer() && !QRcode.empty() && !transferContent.empty();
}

PaymentResult QRBankTransfer::processPayment() {
    if (getStatus() == PAID) return PaymentResult(false, "Giao dich da duoc thanh toan.");
    if (getStatus() == REFUNDED) return PaymentResult(false, "Giao dich da hoan tien.");
    if (QRcode.empty()) generateQRCode();
    if (!verifyQRTransaction()) return PaymentResult(false, "Thong tin chuyen khoan QR khong hop le.");

    setStatus(PAID);
    return PaymentResult(true, "Thanh toan bang ma QR thanh cong.");
}

void QRBankTransfer::displayPayment() const {
    BankTransferPayment::displayPayment();
    cout << "Ma QR: " << QRcode << endl;
    cout << "Noi dung chuyen khoan: " << transferContent << endl;
}