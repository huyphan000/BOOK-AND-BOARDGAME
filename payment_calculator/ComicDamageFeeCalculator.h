#pragma once
#include "ComicBookFeeCalculator.h"

class ComicDamageFeeCalculator : public ComicBookFeeCalculator {
private:
    DamageLevel damageLevel;

public:
    ComicDamageFeeCalculator(double pricePerMonth = 0, double lateFee = 0,
        double minorFee = 0, double majorFee = 0,
        DamageLevel level = NO_DAMAGE, double vat = 0.08);

    DamageLevel getDamageLevel() const;
    void setDamageLevel(DamageLevel level);

    double calculateDamageFee() const;
};
