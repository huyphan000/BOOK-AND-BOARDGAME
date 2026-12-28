#include "BoardGameDamageFeeCalculator.h"

BoardGameDamageFeeCalculator::BoardGameDamageFeeCalculator(double pricePerHour, double lateFee,
    double minorFee, double majorFee, DamageLevel level, double vat)
    : BoardGameFeeCalculator(pricePerHour, lateFee, minorFee, majorFee, vat),
    damageLevel(level) {
}

DamageLevel BoardGameDamageFeeCalculator::getDamageLevel() const { return damageLevel; }
void BoardGameDamageFeeCalculator::setDamageLevel(DamageLevel level) { damageLevel = level; }

double BoardGameDamageFeeCalculator::calculateDamageFee() const {
    if (damageLevel == MINOR_DAMAGE) return damageFeeMinor;
    if (damageLevel == MAJOR_DAMAGE) return damageFeeMajor;
    return 0.0;
}