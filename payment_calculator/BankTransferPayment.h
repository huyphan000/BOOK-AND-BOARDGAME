#pragma once
#include "Payment.h"

class BankTransferPayment : public Payment {
protected:
    string bankName;
    string transactionReference;
    string accountNumber;

public:
    BankTransferPayment(string id, string tid, double a,
        string bank, string reference, string account, double fee = 0);

    string getBankName() const;
    string getTransactionReference() const;
    string getAccountNumber() const;

    bool checkReference() const;
    bool verifyBankTransfer() const;

    PaymentResult processPayment() override;
    void displayPayment() const override;
};
