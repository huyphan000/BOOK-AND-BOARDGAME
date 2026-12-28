#include "FeeCalculator.h"

ComicBookFeeCalculator::ComicBookFeeCalculator(double rentalPrice,
    double lateFee,
    double minorFee,
    double majorFee,
    double vat)
    : FeeCalculator(vat) {
    rentalPricePerMonth = rentalPrice;
    lateFeePerDay = lateFee;
    damageFeeMinor = minorFee;
    damageFeeMajor = majorFee;
}

double ComicBookFeeCalculator::getRentalPricePerMonth() const {
    return rentalPricePerMonth;
}

double ComicBookFeeCalculator::getLateFeePerDay() const {
    return lateFeePerDay;
}

double ComicBookFeeCalculator::getDamageFeeMinor() const {
    return damageFeeMinor;
}

double ComicBookFeeCalculator::getDamageFeeMajor() const {
    return damageFeeMajor;
}

void ComicBookFeeCalculator::setRentalPricePerMonth(double price) {
    if (price >= 0) {
        rentalPricePerMonth = price;
    }
}

void ComicBookFeeCalculator::setLateFeePerDay(double fee) {
    if (fee >= 0) {
        lateFeePerDay = fee;
    }
}

void ComicBookFeeCalculator::setDamageFeeMinor(double fee) {
    if (fee >= 0) {
        damageFeeMinor = fee;
    }
}

void ComicBookFeeCalculator::setDamageFeeMajor(double fee) {
    if (fee >= 0) {
        damageFeeMajor = fee;
    }
}
