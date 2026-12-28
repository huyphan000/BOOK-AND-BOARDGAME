#include "BoardGameRentalFeeCalculator.h"

BoardGameRentalFeeCalculator::BoardGameRentalFeeCalculator(double pricePerHour, double lateFee,
    double minorFee, double majorFee, int hours, double vat)
    : BoardGameFeeCalculator(pricePerHour, lateFee, minorFee, majorFee, vat),
    rentalHours(hours >= 0 ? hours : 0) {
}

int BoardGameRentalFeeCalculator::getRentalHours() const { return rentalHours; }

void BoardGameRentalFeeCalculator::setRentalHours(int hours) {
    if (hours >= 0) rentalHours = hours;
}

double BoardGameRentalFeeCalculator::calculateRentalFee() const {
    return rentalPricePerHour * rentalHours;
}