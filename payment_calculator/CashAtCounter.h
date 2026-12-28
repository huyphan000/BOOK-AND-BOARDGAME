#pragma once
#include "CashPayment.h"

class CashAtCounter : public CashPayment {
private:
    string counterID;
    string staffID;
    string cashierName;

public:
    CashAtCounter(string id, string tid, double a, double received,
        string cid, string sid, string cashier, double fee = 0);

    string getCounterID() const;
    string getStaffID() const;
    string getCashierName() const;
    void setCashierName(string name);

    PaymentResult processPayment() override;
    void displayPayment() const override;
};