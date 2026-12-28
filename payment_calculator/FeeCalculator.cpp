#include "FeeCalculator.h"

FeeCalculator::FeeCalculator(double rate) : vatRate(rate >= 0 ? rate : 0.08) {}

double FeeCalculator::clampNonNegative(double value) const {
    return value >= 0 ? value : 0.0;
}

double FeeCalculator::getVATRate() const {
    return vatRate;
}

void FeeCalculator::setVATRate(double rate) {
    if (rate >= 0) {
        vatRate = rate;
    }
}

double FeeCalculator::calculateSubtotal(double rentalFee, double lateFee, double damageFee) const {
    return clampNonNegative(rentalFee) + clampNonNegative(lateFee) + clampNonNegative(damageFee);
}

double FeeCalculator::calculateLateFee(int lateDays, double lateFeePerDay) const {
    if (lateDays <= 0 || lateFeePerDay <= 0) return 0.0;
    return lateDays * lateFeePerDay;
}

double FeeCalculator::calculateVAT(double subtotal) const {
    return clampNonNegative(subtotal) * vatRate;
}

double FeeCalculator::calculateFinalPayable(double subtotal) const {
    double safeSub = clampNonNegative(subtotal);
    return safeSub + calculateVAT(safeSub);
}

double FeeCalculator::calculateRefundAmount(double paidAmount, double deduction) const {
    double result = clampNonNegative(paidAmount) - clampNonNegative(deduction);
    return result > 0 ? result : 0.0;
}