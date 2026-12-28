#pragma once
#include "EWalletPayment.h"

class ZaloPayPayment : public EWalletPayment {
private:
    string zaloPayStatus;

public:
    ZaloPayPayment(string id, string tid, double a,
        string account, string code, double fee = 0);

    string getZaloPayStatus() const;
    bool verifyZaloPayAccount() const;

    PaymentResult processPayment() override;
    void displayPayment() const override;
};
