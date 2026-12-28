#pragma once
#include "BankTransferPayment.h"

class CreditCardPayment : public BankTransferPayment {
private:
    string cardHolderName;
    string cardLast4Digits;
    string cardType;
    string posTerminalID;

public:
    CreditCardPayment(string id, string tid, double a,
        string bank, string reference,
        string holder, string last4,
        string type, string posID, double fee = 0);

    string getCardHolderName() const;
    string getCardLast4Digits() const;
    string getCardType() const;
    string getPosTerminalID() const;

    bool verifyCardInfo() const;

    PaymentResult processPayment() override;
    void displayPayment() const override;
};
