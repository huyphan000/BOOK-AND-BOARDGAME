#include "FeeCalculator.h"

ComicRentalFeeCalculator::ComicRentalFeeCalculator(double rentalPrice,
    double lateFee,
    double minorFee,
    double majorFee,
    int months,
    double vat)
    : ComicBookFeeCalculator(rentalPrice, lateFee,
        minorFee, majorFee, vat) {
    rentalMonths = (months >= 0) ? months : 0;
}

int ComicRentalFeeCalculator::getRentalMonths() const {
    return rentalMonths;
}

void ComicRentalFeeCalculator::setRentalMonths(int months) {
    if (months >= 0) {
        rentalMonths = months;
    }
}

double ComicRentalFeeCalculator::calculateRentalFee() const {
    return getRentalPricePerMonth() * rentalMonths;
}
