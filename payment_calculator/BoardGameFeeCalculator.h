#pragma once
#include "FeeCalculator.h"

class BoardGameFeeCalculator : public FeeCalculator {
protected:
    double rentalPricePerHour;
    double lateFeePerDay;
    double damageFeeMinor;
    double damageFeeMajor;

public:
    BoardGameFeeCalculator(double pricePerHour = 0, double lateFee = 0,
        double minorFee = 0, double majorFee = 0, double vat = 0.08);

    double getRentalPricePerHour() const;
    double getLateFeePerDay() const;
    double getDamageFeeMinor() const;
    double getDamageFeeMajor() const;

    void setRentalPricePerHour(double price);
    void setLateFeePerDay(double fee);
    void setDamageFeeMinor(double fee);
    void setDamageFeeMajor(double fee);
};
