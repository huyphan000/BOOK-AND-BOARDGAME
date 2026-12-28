#pragma once
#include "BoardGameFeeCalculator.h"

class BoardGameDamageFeeCalculator : public BoardGameFeeCalculator {
private:
    DamageLevel damageLevel;

public:
    BoardGameDamageFeeCalculator(double pricePerHour = 0, double lateFee = 0,
        double minorFee = 0, double majorFee = 0,
        DamageLevel level = NO_DAMAGE, double vat = 0.08);

    DamageLevel getDamageLevel() const;
    void setDamageLevel(DamageLevel level);

    double calculateDamageFee() const;
};
