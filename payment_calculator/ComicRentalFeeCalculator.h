#pragma once
#include "ComicBookFeeCalculator.h"

class ComicRentalFeeCalculator : public ComicBookFeeCalculator {
private:
    int rentalMonths;

public:
    ComicRentalFeeCalculator(double pricePerMonth = 0, double lateFee = 0,
        double minorFee = 0, double majorFee = 0, int months = 0, double vat = 0.08);

    int getRentalMonths() const;
    void setRentalMonths(int months);

    double calculateRentalFee() const;
};
