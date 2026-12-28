#include "ComicDamageFeeCalculator.h"

ComicDamageFeeCalculator::ComicDamageFeeCalculator(double pricePerMonth, double lateFee,
    double minorFee, double majorFee, DamageLevel level, double vat)
    : ComicBookFeeCalculator(pricePerMonth, lateFee, minorFee, majorFee, vat),
    damageLevel(level) {
}

DamageLevel ComicDamageFeeCalculator::getDamageLevel() const { return damageLevel; }
void ComicDamageFeeCalculator::setDamageLevel(DamageLevel level) { damageLevel = level; }

double ComicDamageFeeCalculator::calculateDamageFee() const {
    // Truy xuat truc tiep bien protected damageFeeMinor / damageFeeMajor tu lop cha
    if (damageLevel == MINOR_DAMAGE) return damageFeeMinor;
    if (damageLevel == MAJOR_DAMAGE) return damageFeeMajor;
    return 0.0;
}