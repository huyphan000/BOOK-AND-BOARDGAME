#include "FeeCalculator.h"

BoardGameDamageFeeCalculator::BoardGameDamageFeeCalculator(double rentalPrice,
    double lateFee,
    double minorFee,
    double majorFee,
    DamageLevel level,
    double vat)
    : BoardGameFeeCalculator(rentalPrice, lateFee,
        minorFee, majorFee, vat) {
    damageLevel = level;
}

DamageLevel BoardGameDamageFeeCalculator::getDamageLevel() const {
    return damageLevel;
}

void BoardGameDamageFeeCalculator::setDamageLevel(DamageLevel level) {
    damageLevel = level;
}

double BoardGameDamageFeeCalculator::calculateDamageFee() const {
    if (damageLevel == MINOR_DAMAGE) {
        return getDamageFeeMinor();
    }

    if (damageLevel == MAJOR_DAMAGE) {
        return getDamageFeeMajor();
    }

    return 0;
}
