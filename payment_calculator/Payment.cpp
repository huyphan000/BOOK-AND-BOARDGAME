#include "Payment.h"

Payment::Payment(string id, string tid, double a, double fee)
    : paymentID(id), transactionID(tid),
    amount(a >= 0 ? a : 0),
    transactionFee(fee >= 0 ? fee : 0),
    totalAmount(0), paymentDate(""), status(UNPAID) {
    updateTotalAmount();
}

void Payment::updateTotalAmount() {
    totalAmount = amount + transactionFee;
}

void Payment::setStatus(PaymentStatus s) {
    status = s;
}

string Payment::statusToString() const {
    if (status == PAID) return "DA THANH TOAN";
    if (status == REFUNDED) return "DA HOAN TIEN";
    return "CHUA THANH TOAN";
}

string Payment::getPaymentID() const { return paymentID; }
string Payment::getTransactionID() const { return transactionID; }
double Payment::getAmount() const { return amount; }
double Payment::getTransactionFee() const { return transactionFee; }
double Payment::getTotalAmount() const { return totalAmount; }
string Payment::getPaymentDate() const { return paymentDate; }
PaymentStatus Payment::getStatus() const { return status; }

void Payment::setPaymentDate(string date) { paymentDate = date; }

double Payment::calculateTotalAmount() {
    updateTotalAmount();
    return totalAmount;
}

PaymentResult Payment::refundPayment() {
    if (status != PAID) {
        return PaymentResult(false, "Chi co the hoan tien cho giao dich da thanh toan.");
    }
    setStatus(REFUNDED);
    return PaymentResult(true, "Hoan tien thanh cong.");
}

void Payment::displayPayment() const {
    cout << "Ma thanh toan: " << paymentID << endl;
    cout << "Ma giao dich: " << transactionID << endl;
    cout << "So tien: " << amount << " VND" << endl;
    cout << "Phi giao dich: " << transactionFee << " VND" << endl;
    cout << "Tong thanh toan: " << totalAmount << " VND" << endl;
    cout << "Ngay thanh toan: " << (paymentDate.empty() ? "Chua cap nhat" : paymentDate) << endl;
    cout << "Trang thai: " << statusToString() << endl;
}