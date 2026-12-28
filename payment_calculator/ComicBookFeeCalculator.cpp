#include "ComicBookFeeCalculator.h"

ComicBookFeeCalculator::ComicBookFeeCalculator(double pricePerMonth, double lateFee,
    double minorFee, double majorFee, double vat)
    : FeeCalculator(vat),
    rentalPricePerMonth(clampNonNegative(pricePerMonth)),
    lateFeePerDay(clampNonNegative(lateFee)),
    damageFeeMinor(clampNonNegative(minorFee)),
    damageFeeMajor(clampNonNegative(majorFee)) {
}

double ComicBookFeeCalculator::getRentalPricePerMonth() const { return rentalPricePerMonth; }
double ComicBookFeeCalculator::getLateFeePerDay() const { return lateFeePerDay; }
double ComicBookFeeCalculator::getDamageFeeMinor() const { return damageFeeMinor; }
double ComicBookFeeCalculator::getDamageFeeMajor() const { return damageFeeMajor; }

void ComicBookFeeCalculator::setRentalPricePerMonth(double price) {
    rentalPricePerMonth = clampNonNegative(price);
}
void ComicBookFeeCalculator::setLateFeePerDay(double fee) {
    lateFeePerDay = clampNonNegative(fee);
}
void ComicBookFeeCalculator::setDamageFeeMinor(double fee) {
    damageFeeMinor = clampNonNegative(fee);
}
void ComicBookFeeCalculator::setDamageFeeMajor(double fee) {
    damageFeeMajor = clampNonNegative(fee);
}