#include "ComicRentalFeeCalculator.h"

ComicRentalFeeCalculator::ComicRentalFeeCalculator(double pricePerMonth, double lateFee,
    double minorFee, double majorFee, int months, double vat)
    : ComicBookFeeCalculator(pricePerMonth, lateFee, minorFee, majorFee, vat),
    rentalMonths(months >= 0 ? months : 0) {
}

int ComicRentalFeeCalculator::getRentalMonths() const { return rentalMonths; }

void ComicRentalFeeCalculator::setRentalMonths(int months) {
    if (months >= 0) rentalMonths = months;
}

double ComicRentalFeeCalculator::calculateRentalFee() const {
    // Truy xuat truc tiep bien protected rentalPricePerMonth tu lop cha
    return rentalPricePerMonth * rentalMonths;
}