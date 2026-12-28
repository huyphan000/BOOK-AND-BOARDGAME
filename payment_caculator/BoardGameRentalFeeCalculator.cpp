#include "FeeCalculator.h"

BoardGameRentalFeeCalculator::BoardGameRentalFeeCalculator(double rentalPrice,
    double lateFee,
    double minorFee,
    double majorFee,
    int hours,
    double vat)
    : BoardGameFeeCalculator(rentalPrice, lateFee,
        minorFee, majorFee, vat) {
    rentalHours = (hours >= 0) ? hours : 0;
}

int BoardGameRentalFeeCalculator::getRentalHours() const {
    return rentalHours;
}

void BoardGameRentalFeeCalculator::setRentalHours(int hours) {
    if (hours >= 0) {
        rentalHours = hours;
    }
}

double BoardGameRentalFeeCalculator::calculateRentalFee() const {
    return getRentalPricePerHour() * rentalHours;
}
