#pragma once
#include <iostream>
using namespace std;

enum DamageLevel {
    NO_DAMAGE = 0,
    MINOR_DAMAGE = 1,
    MAJOR_DAMAGE = 2
};

class FeeCalculator {
private:
    double vatRate;

protected:
    // Ham ho tro noi bo cho cac lop con tai su dung (dam bao gia tri >= 0)
    double clampNonNegative(double value) const;

public:
    FeeCalculator(double rate = 0.08);
    virtual ~FeeCalculator() = default;

    double getVATRate() const;
    void setVATRate(double rate);

    double calculateSubtotal(double rentalFee, double lateFee, double damageFee) const;
    double calculateLateFee(int lateDays, double lateFeePerDay) const;
    double calculateVAT(double subtotal) const;
    double calculateFinalPayable(double subtotal) const;
    double calculateRefundAmount(double paidAmount, double deduction) const;
};
