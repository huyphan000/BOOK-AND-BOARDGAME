#pragma once
#include <iostream>
#include <string>
using namespace std;

enum PaymentStatus {
    UNPAID = 0,
    PAID = 1,
    REFUNDED = 2
};

struct PaymentResult {
    bool success;
    string message;

    PaymentResult(bool s = false, string msg = "") : success(s), message(msg) {}
};

class Payment {
private:
    string paymentID;
    string transactionID;
    double amount;
    double transactionFee;
    double totalAmount;
    string paymentDate;
    PaymentStatus status;

protected:
    // Cac ham protected cho lop con goi noi bo
    void updateTotalAmount();
    void setStatus(PaymentStatus s);
    string statusToString() const;

public:
    Payment(string id, string tid, double a, double fee = 0);
    virtual ~Payment() = default;

    string getPaymentID() const;
    string getTransactionID() const;
    double getAmount() const;
    double getTransactionFee() const;
    double getTotalAmount() const;
    string getPaymentDate() const;
    PaymentStatus getStatus() const;

    void setPaymentDate(string date);
    double calculateTotalAmount();

    virtual PaymentResult processPayment() = 0;
    virtual PaymentResult refundPayment();
    virtual void displayPayment() const;
};
