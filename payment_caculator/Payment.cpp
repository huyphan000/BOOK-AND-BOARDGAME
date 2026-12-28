#include "Payment.h"

PaymentResult::PaymentResult(bool s, string m)
    : success(s), message(m) {
}

Payment::Payment(string id, string tid, double a,
    double fee, string date)
    : paymentID(id),
    transactionID(tid),
    amount(a),
    transactionFee(fee),
    totalAmount(0),
    paymentDate(date),
    status(UNPAID) {
    if (amount < 0) amount = 0;
    if (transactionFee < 0) transactionFee = 0;

    calculateTotalAmount();
}

Payment::~Payment() {}

string Payment::getPaymentID() const {
    return paymentID;
}

string Payment::getTransactionID() const {
    return transactionID;
}

double Payment::getAmount() const {
    return amount;
}

double Payment::getTransactionFee() const {
    return transactionFee;
}

double Payment::getTotalAmount() const {
    return totalAmount;
}

string Payment::getPaymentDate() const {
    return paymentDate;
}

PaymentStatus Payment::getStatus() const {
    return status;
}

void Payment::setTransactionFee(double fee) {
    if (fee >= 0) {
        transactionFee = fee;
        calculateTotalAmount();
    }
}

void Payment::setPaymentDate(string date) {
    paymentDate = date;
}

void Payment::setStatus(PaymentStatus s) {
    status = s;
}

double Payment::calculateTotalAmount() {
    totalAmount = amount + transactionFee;
    return totalAmount;
}

PaymentResult Payment::refundPayment() {
    if (status != PAID) {
        return PaymentResult(
            false,
            "Khong the hoan tien: giao dich chua thanh toan."
        );
    }

    status = REFUNDED;

    return PaymentResult(
        true,
        "Hoan tien thanh cong."
    );
}

void Payment::displayPayment() const {
    cout << "\n========== THONG TIN THANH TOAN ==========\n";
    cout << "Ma thanh toan: " << paymentID << endl;
    cout << "Ma giao dich thue: " << transactionID << endl;
    cout << "So tien: " << amount << " VND\n";
    cout << "Phi giao dich: " << transactionFee << " VND\n";
    cout << "Tong thanh toan: " << totalAmount << " VND\n";
    cout << "Ngay thanh toan: " << paymentDate << endl;

    cout << "Trang thai: ";
    if (status == UNPAID) {
        cout << "Chua thanh toan\n";
    }
    else if (status == PAID) {
        cout << "Da thanh toan\n";
    }
    else {
        cout << "Da hoan tien\n";
    }
}
