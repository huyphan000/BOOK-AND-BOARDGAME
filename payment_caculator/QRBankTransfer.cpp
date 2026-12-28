#include "Payment.h"

QRBankTransfer::QRBankTransfer(string id, string tid, double a,
    string bank, string reference,
    string account, string qr,
    string content)
    : BankTransferPayment(id, tid, a,
        bank, reference, account),
    QRcode(qr),
    transferContent(content) {
}

string QRBankTransfer::getQRcode() const {
    return QRcode;
}

string QRBankTransfer::getTransferContent() const {
    return transferContent;
}

string QRBankTransfer::generateQRCode() {
    QRcode = getBankName() + "|" +
        getAccountNumber() + "|" +
        getTransactionID() + "|" +
        to_string(getTotalAmount());
    return QRcode;
}

bool QRBankTransfer::scanQRCode() const {
    return !QRcode.empty();
}

bool QRBankTransfer::verifyQRTransaction() const {
    return scanQRCode() &&
        !transferContent.empty() &&
        verifyBankTransfer();
}

PaymentResult QRBankTransfer::processPayment() {
    if (getStatus() == PAID) {
        return PaymentResult(false, "Giao dich da duoc thanh toan.");
    }

    if (getStatus() == REFUNDED) {
        return PaymentResult(false, "Giao dich da hoan tien.");
    }

    if (!verifyQRTransaction()) {
        return PaymentResult(false, "Thong tin ma QR khong hop le.");
    }

    setStatus(PAID);

    return PaymentResult(true, "Thanh toan QR thanh cong (mo phong).");
}

void QRBankTransfer::displayPayment() const {
    BankTransferPayment::displayPayment();
    cout << "Ma QR: " << QRcode << endl;
    cout << "Noi dung chuyen khoan: " << transferContent << endl;
}
