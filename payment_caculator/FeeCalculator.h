#ifndef FEE_CALCULATOR_H
#define FEE_CALCULATOR_H

#include <iostream>
#include <string>
using namespace std;

// Muc do hu hong cua san pham
enum DamageLevel {
    NO_DAMAGE,       // Khong hu hong
    MINOR_DAMAGE,    // Hu hong nhe
    MAJOR_DAMAGE     // Hu hong nang
};

// =====================================================
// 1. LOP CHA: FeeCalculator
// =====================================================

class FeeCalculator {
private:
    double vatRate; // Thue VAT, mac dinh 8%

public:
    FeeCalculator(double rate = 0.08);
    virtual ~FeeCalculator();

    // Getter va setter
    double getVATRate() const;
    void setVATRate(double rate);

    // Tinh tong tien truoc thue
    double calculateSubtotal(double rentalFee,
        double lateFee,
        double damageFee) const;

    // Tinh phi tre han theo ngay
    double calculateLateFee(int lateDays,
        double lateFeePerDay) const;

    // Tinh thue VAT
    double calculateVAT(double subtotal) const;

    // Tinh tong tien khach phai tra sau VAT
    double calculateFinalPayable(double subtotal) const;

    // Tinh tien hoan tra sau khi tru khoan khau tru
    double calculateRefundAmount(double paidAmount,
        double deduction) const;
};

// =====================================================
// 2. LOP CON: ComicBookFeeCalculator
// =====================================================

class ComicBookFeeCalculator : public FeeCalculator {
private:
    double rentalPricePerMonth;
    double lateFeePerDay;
    double damageFeeMinor;
    double damageFeeMajor;

public:
    ComicBookFeeCalculator(double rentalPrice = 0,
        double lateFee = 0,
        double minorFee = 0,
        double majorFee = 0,
        double vat = 0.08);

    // Getter
    double getRentalPricePerMonth() const;
    double getLateFeePerDay() const;
    double getDamageFeeMinor() const;
    double getDamageFeeMajor() const;

    // Setter
    void setRentalPricePerMonth(double price);
    void setLateFeePerDay(double fee);
    void setDamageFeeMinor(double fee);
    void setDamageFeeMajor(double fee);
};

// =====================================================
// 3. LOP CHAU: ComicRentalFeeCalculator
// =====================================================

class ComicRentalFeeCalculator : public ComicBookFeeCalculator {
private:
    int rentalMonths;

public:
    ComicRentalFeeCalculator(double rentalPrice,
        double lateFee,
        double minorFee,
        double majorFee,
        int months,
        double vat = 0.08);

    int getRentalMonths() const;
    void setRentalMonths(int months);

    // Tinh tien thue truyen theo thang
    double calculateRentalFee() const;
};

// =====================================================
// 4. LOP CHAU: ComicDamageFeeCalculator
// =====================================================

class ComicDamageFeeCalculator : public ComicBookFeeCalculator {
private:
    DamageLevel damageLevel;

public:
    ComicDamageFeeCalculator(double rentalPrice,
        double lateFee,
        double minorFee,
        double majorFee,
        DamageLevel level,
        double vat = 0.08);

    DamageLevel getDamageLevel() const;
    void setDamageLevel(DamageLevel level);

    // Tinh phi hu hong truyen
    double calculateDamageFee() const;
};

// =====================================================
// 5. LOP CON: BoardGameFeeCalculator
// =====================================================

class BoardGameFeeCalculator : public FeeCalculator {
private:
    double rentalPricePerHour;
    double lateFeePerDay;
    double damageFeeMinor;
    double damageFeeMajor;

public:
    BoardGameFeeCalculator(double rentalPrice = 0,
        double lateFee = 0,
        double minorFee = 0,
        double majorFee = 0,
        double vat = 0.08);

    // Getter
    double getRentalPricePerHour() const;
    double getLateFeePerDay() const;
    double getDamageFeeMinor() const;
    double getDamageFeeMajor() const;

    // Setter
    void setRentalPricePerHour(double price);
    void setLateFeePerDay(double fee);
    void setDamageFeeMinor(double fee);
    void setDamageFeeMajor(double fee);
};

// =====================================================
// 6. LOP CHAU: BoardGameRentalFeeCalculator
// =====================================================

class BoardGameRentalFeeCalculator : public BoardGameFeeCalculator {
private:
    int rentalHours;

public:
    BoardGameRentalFeeCalculator(double rentalPrice,
        double lateFee,
        double minorFee,
        double majorFee,
        int hours,
        double vat = 0.08);

    int getRentalHours() const;
    void setRentalHours(int hours);

    // Tinh tien thue board game theo gio
    double calculateRentalFee() const;
};

// =====================================================
// 7. LOP CHAU: BoardGameDamageFeeCalculator
// =====================================================

class BoardGameDamageFeeCalculator : public BoardGameFeeCalculator {
private:
    DamageLevel damageLevel;

public:
    BoardGameDamageFeeCalculator(double rentalPrice,
        double lateFee,
        double minorFee,
        double majorFee,
        DamageLevel level,
        double vat = 0.08);

    DamageLevel getDamageLevel() const;
    void setDamageLevel(DamageLevel level);

    // Tinh phi hu hong board game
    double calculateDamageFee() const;
};

#endif
