#include "FeeCalculator.h"

ComicDamageFeeCalculator::ComicDamageFeeCalculator(double rentalPrice,
    double lateFee,
    double minorFee,
    double majorFee,
    DamageLevel level,
    double vat)
    : ComicBookFeeCalculator(rentalPrice, lateFee,
        minorFee, majorFee, vat) {
    damageLevel = level;
}

DamageLevel ComicDamageFeeCalculator::getDamageLevel() const {
    return damageLevel;
}

void ComicDamageFeeCalculator::setDamageLevel(DamageLevel level) {
    damageLevel = level;
}

double ComicDamageFeeCalculator::calculateDamageFee() const {
    if (damageLevel == MINOR_DAMAGE) {
        return getDamageFeeMinor();
    }

    if (damageLevel == MAJOR_DAMAGE) {
        return getDamageFeeMajor();
    }

    return 0;
}
