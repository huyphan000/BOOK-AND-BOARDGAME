#include "BoardGameFeeCalculator.h"

BoardGameFeeCalculator::BoardGameFeeCalculator(double pricePerHour, double lateFee,
    double minorFee, double majorFee, double vat)
    : FeeCalculator(vat),
    rentalPricePerHour(clampNonNegative(pricePerHour)),
    lateFeePerDay(clampNonNegative(lateFee)),
    damageFeeMinor(clampNonNegative(minorFee)),
    damageFeeMajor(clampNonNegative(majorFee)) {
}

double BoardGameFeeCalculator::getRentalPricePerHour() const { return rentalPricePerHour; }
double BoardGameFeeCalculator::getLateFeePerDay() const { return lateFeePerDay; }
double BoardGameFeeCalculator::getDamageFeeMinor() const { return damageFeeMinor; }
double BoardGameFeeCalculator::getDamageFeeMajor() const { return damageFeeMajor; }

void BoardGameFeeCalculator::setRentalPricePerHour(double price) {
    rentalPricePerHour = clampNonNegative(price);
}
void BoardGameFeeCalculator::setLateFeePerDay(double fee) {
    lateFeePerDay = clampNonNegative(fee);
}
void BoardGameFeeCalculator::setDamageFeeMinor(double fee) {
    damageFeeMinor = clampNonNegative(fee);
}
void BoardGameFeeCalculator::setDamageFeeMajor(double fee) {
    damageFeeMajor = clampNonNegative(fee);
}