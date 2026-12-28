#include "Payment.h"

CreditCardPayment::CreditCardPayment(string id, string tid, double a,
    string bank, string reference,
    string holder, string last4,
    string type, string posID, double fee)
    // Truyen chuoi "CARD-XXXX" vao accountNumber cua lop cha
    : BankTransferPayment(id, tid, a, bank, reference, "CARD-" + last4, fee),
    cardHolderName(holder),
    cardLast4Digits(last4),
    cardType(type),
    posTerminalID(posID) {
}

string CreditCardPayment::getCardHolderName() const { return cardHolderName; }
string CreditCardPayment::getCardLast4Digits() const { return cardLast4Digits; }
string CreditCardPayment::getCardType() const { return cardType; }
string CreditCardPayment::getPosTerminalID() const { return posTerminalID; }

bool CreditCardPayment::verifyCardInfo() const {
    return !cardHolderName.empty() &&
        cardLast4Digits.length() == 4 &&
        !cardType.empty() &&
        !posTerminalID.empty() &&
        verifyBankTransfer();
}

PaymentResult CreditCardPayment::processPayment() {
    if (getStatus() == PAID) {
        return PaymentResult(false, "Giao dich da duoc thanh toan.");
    }

    if (getStatus() == REFUNDED) {
        return PaymentResult(false, "Giao dich da hoan tien.");
    }

    if (!verifyCardInfo()) {
        return PaymentResult(false, "Thong tin the tin dung khong hop le (4 so cuoi phai du 4 ky tu).");
    }

    setStatus(PAID);
    return PaymentResult(true, "Quet the tin dung thanh cong (mo phong POS).");
}

void CreditCardPayment::displayPayment() const {
    Payment::displayPayment(); // Goi lop ong de khong in bi lap
    cout << "Ngan hang phat hanh: " << getBankName() << endl;
    cout << "Ma tham chieu POS: " << getTransactionReference() << endl;
    cout << "Loai the: " << cardType << endl;
    cout << "So the: **** **** **** " << cardLast4Digits << endl;
    cout << "Chu the: " << cardHolderName << endl;
    cout << "Ma may POS: " << posTerminalID << endl;
}