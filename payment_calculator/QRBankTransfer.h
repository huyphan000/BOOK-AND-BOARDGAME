#pragma once
#include "BankTransferPayment.h"

class QRBankTransfer : public BankTransferPayment {
private:
    string QRcode;
    string transferContent;

public:
    QRBankTransfer(string id, string tid, double a,
        string bank, string reference, string account,
        string qr, string content, double fee = 0);

    string getQRCode() const;
    string getTransferContent() const;

    string generateQRCode();
    bool verifyQRTransaction() const;

    PaymentResult processPayment() override;
    void displayPayment() const override;
};
