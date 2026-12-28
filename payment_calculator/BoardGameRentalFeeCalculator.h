#pragma once
#include "BoardGameFeeCalculator.h"

class BoardGameRentalFeeCalculator : public BoardGameFeeCalculator {
private:
    int rentalHours;

public:
    BoardGameRentalFeeCalculator(double pricePerHour = 0, double lateFee = 0,
        double minorFee = 0, double majorFee = 0, int hours = 0, double vat = 0.08);

    int getRentalHours() const;
    void setRentalHours(int hours);

    double calculateRentalFee() const;
};