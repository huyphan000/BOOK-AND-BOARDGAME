#pragma once
#include "Payment.h"

class EWalletPayment : public Payment {
protected:
    string walletProvider;
    string walletID;
    string transactionCode;

public:
    EWalletPayment(string id, string tid, double a,
        string provider, string wid, string code, double fee = 0);

    string getWalletProvider() const;
    string getWalletID() const;
    string getTransactionCode() const;

    bool verifyWallet() const;
    bool confirmTransaction() const;

    PaymentResult processPayment() override;
    void displayPayment() const override;
};
