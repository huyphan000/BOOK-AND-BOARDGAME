#pragma once
#include "FeeCalculator.h"

class ComicBookFeeCalculator : public FeeCalculator {
protected:
    double rentalPricePerMonth;
    double lateFeePerDay;
    double damageFeeMinor;
    double damageFeeMajor;

public:
    ComicBookFeeCalculator(double pricePerMonth = 0, double lateFee = 0,
        double minorFee = 0, double majorFee = 0, double vat = 0.08);

    double getRentalPricePerMonth() const;
    double getLateFeePerDay() const;
    double getDamageFeeMinor() const;
    double getDamageFeeMajor() const;

    void setRentalPricePerMonth(double price);
    void setLateFeePerDay(double fee);
    void setDamageFeeMinor(double fee);
    void setDamageFeeMajor(double fee);
};
