#pragma once
#include "EWalletPayment.h"

class MomoPayment : public EWalletPayment {
private:
    string momoStatus;

public:
    MomoPayment(string id, string tid, double a,
        string account, string code, double fee = 0);

    string getMomoStatus() const;
    bool verifyMomoAccount() const;

    PaymentResult processPayment() override;
    void displayPayment() const override;
};
