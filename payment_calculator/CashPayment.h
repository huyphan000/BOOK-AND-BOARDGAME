#pragma once
#include "Payment.h"

class CashPayment : public Payment {
protected:
    double receivedAmount;
    double changeAmount;

public:
    CashPayment(string id, string tid, double a, double received, double fee = 0);

    double getReceivedAmount() const;
    double getChangeAmount() const;

    bool verifyCashAmount() const;
    double calculateChange();

    PaymentResult processPayment() override;
    void displayPayment() const override;
};
