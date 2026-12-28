#include "FeeCalculator.h"

FeeCalculator::FeeCalculator(double rate) {
    vatRate = (rate >= 0 && rate <= 1) ? rate : 0.08;
}

FeeCalculator::~FeeCalculator() {}

double FeeCalculator::getVATRate() const {
    return vatRate;
}

void FeeCalculator::setVATRate(double rate) {
    if (rate >= 0 && rate <= 1) {
        vatRate = rate;
    }
}

double FeeCalculator::calculateSubtotal(double rentalFee,
    double lateFee,
    double damageFee) const {
    if (rentalFee < 0 || lateFee < 0 || damageFee < 0) {
        return 0;
    }

    return rentalFee + lateFee + damageFee;
}

double FeeCalculator::calculateLateFee(int lateDays,
    double lateFeePerDay) const {
    if (lateDays < 0 || lateFeePerDay < 0) {
        return 0;
    }

    return lateDays * lateFeePerDay;
}

double FeeCalculator::calculateVAT(double subtotal) const {
    if (subtotal < 0) {
        return 0;
    }

    return subtotal * vatRate;
}

double FeeCalculator::calculateFinalPayable(double subtotal) const {
    if (subtotal < 0) {
        return 0;
    }

    return subtotal + calculateVAT(subtotal);
}

double FeeCalculator::calculateRefundAmount(double paidAmount,
    double deduction) const {
    if (paidAmount < 0 || deduction < 0 ||
        deduction > paidAmount) {
        return 0;
    }

    return paidAmount - deduction;
}
