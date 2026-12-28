#include "FeeCalculator.h"

BoardGameFeeCalculator::BoardGameFeeCalculator(double rentalPrice,
    double lateFee,
    double minorFee,
    double majorFee,
    double vat)
    : FeeCalculator(vat) {
    rentalPricePerHour = rentalPrice;
    lateFeePerDay = lateFee;
    damageFeeMinor = minorFee;
    damageFeeMajor = majorFee;
}

double BoardGameFeeCalculator::getRentalPricePerHour() const {
    return rentalPricePerHour;
}

double BoardGameFeeCalculator::getLateFeePerDay() const {
    return lateFeePerDay;
}

double BoardGameFeeCalculator::getDamageFeeMinor() const {
    return damageFeeMinor;
}

double BoardGameFeeCalculator::getDamageFeeMajor() const {
    return damageFeeMajor;
}

void BoardGameFeeCalculator::setRentalPricePerHour(double price) {
    if (price >= 0) {
        rentalPricePerHour = price;
    }
}

void BoardGameFeeCalculator::setLateFeePerDay(double fee) {
    if (fee >= 0) {
        lateFeePerDay = fee;
    }
}

void BoardGameFeeCalculator::setDamageFeeMinor(double fee) {
    if (fee >= 0) {
        damageFeeMinor = fee;
    }
}

void BoardGameFeeCalculator::setDamageFeeMajor(double fee) {
    if (fee >= 0) {
        damageFeeMajor = fee;
    }
}
