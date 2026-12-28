#ifndef PAYMENT_H
#define PAYMENT_H

#include <iostream>
#include <string>
using namespace std;

// =====================================================
// 1. ENUM: PaymentStatus
// =====================================================

enum PaymentStatus {
    UNPAID,     // Chua thanh toan
    PAID,       // Da thanh toan
    REFUNDED    // Da hoan tien
};

// =====================================================
// 2. STRUCT: PaymentResult
// =====================================================

struct PaymentResult {
    bool success;
    string message;

    PaymentResult(bool s = false, string m = "");
};

// =====================================================
// 3. LOP CHA TRUU TUONG: Payment
// =====================================================

class Payment {
private:
    string paymentID;
    string transactionID;
    double amount;
    double transactionFee;
    double totalAmount;
    string paymentDate;
    PaymentStatus status;

public:
    Payment(string id, string tid, double a,
        double fee = 0, string date = "");
    virtual ~Payment();

    // Getter
    string getPaymentID() const;
    string getTransactionID() const;
    double getAmount() const;
    double getTransactionFee() const;
    double getTotalAmount() const;
    string getPaymentDate() const;
    PaymentStatus getStatus() const;

    // Setter
    void setTransactionFee(double fee);
    void setPaymentDate(string date);
    void setStatus(PaymentStatus s);

    // Tinh tong tien thanh toan
    double calculateTotalAmount();

    // Phuong thuc thuan ao: bat buoc lop con cai dat
    virtual PaymentResult processPayment() = 0;

    // Hoan tien
    virtual PaymentResult refundPayment();

    // Hien thi thong tin thanh toan
    virtual void displayPayment() const;
};

// =====================================================
// 4. LOP CON: CashPayment
// =====================================================

class CashPayment : public Payment {
private:
    double receivedAmount;
    double changeAmount;

public:
    CashPayment(string id, string tid, double a,
        double received, double fee = 0);

    // Getter
    double getReceivedAmount() const;
    double getChangeAmount() const;

    // Setter
    void setReceivedAmount(double amount);

    // Kiem tra tien khach dua co du khong
    bool verifyCashAmount() const;

    // Tinh tien thua
    double calculateChange();

    // Xu ly thanh toan tien mat
    PaymentResult processPayment() override;

    // Hien thi thong tin tien mat
    void displayPayment() const override;
};

// =====================================================
// 5. LOP CHAU: CashAtCounter
// =====================================================

class CashAtCounter : public CashPayment {
private:
    string counterID;
    string staffID;
    string cashierName;

public:
    CashAtCounter(string id, string tid, double a,
        double received, string cid, string sid,
        string name, double fee = 0);

    // Getter
    string getCounterID() const;
    string getStaffID() const;
    string getCashierName() const;

    // Setter
    void setCashierName(string name);

    // Xu ly thanh toan tai quay
    PaymentResult processPayment() override;

    // Hien thi thong tin tai quay
    void displayPayment() const override;
};

// =====================================================
// 6. LOP CON: BankTransferPayment
// =====================================================

class BankTransferPayment : public Payment {
private:
    string bankName;
    string transactionReference;
    string accountNumber;

public:
    BankTransferPayment(string id, string tid, double a,
        string bank, string reference,
        string account, double fee = 0);

    // Getter
    string getBankName() const;
    string getTransactionReference() const;
    string getAccountNumber() const;

    // Kiem tra thong tin chuyen khoan
    bool verifyBankTransfer() const;
    bool checkReference() const;

    // Xu ly chuyen khoan
    PaymentResult processPayment() override;

    // Hien thi thong tin chuyen khoan
    void displayPayment() const override;
};

// =====================================================
// 7A. LOP CHAU: QRBankTransfer
// =====================================================

class QRBankTransfer : public BankTransferPayment {
private:
    string QRcode;
    string transferContent;

public:
    QRBankTransfer(string id, string tid, double a,
        string bank, string reference,
        string account, string qr,
        string content);

    // Getter
    string getQRcode() const;
    string getTransferContent() const;

    // Tao va kiem tra ma QR mo phong
    string generateQRCode();
    bool scanQRCode() const;
    bool verifyQRTransaction() const;

    // Xu ly thanh toan QR
    PaymentResult processPayment() override;

    // Hien thi thong tin QR
    void displayPayment() const override;
};

// =====================================================
// 7B. LOP CHAU: CreditCardPayment (Quet the tin dung / POS)
// =====================================================

class CreditCardPayment : public BankTransferPayment {
private:
    string cardHolderName; // Ten chu the
    string cardLast4Digits;// 4 so cuoi the (bao mat, khong luu full so the)
    string cardType;       // Visa, MasterCard, JCB, ...
    string posTerminalID;  // Ma may POS quet the

public:
    CreditCardPayment(string id, string tid, double a,
        string bank, string reference,
        string holder, string last4,
        string type, string posID, double fee = 0);

    // Getter
    string getCardHolderName() const;
    string getCardLast4Digits() const;
    string getCardType() const;
    string getPosTerminalID() const;

    // Kiem tra thong tin the hop le
    bool verifyCardInfo() const;

    // Xu ly quet the
    PaymentResult processPayment() override;

    // Hien thi thong tin giao dich the
    void displayPayment() const override;
};

// =====================================================
// 8. LOP CON: EWalletPayment
// =====================================================

class EWalletPayment : public Payment {
private:
    string walletProvider;
    string walletID;
    string transactionCode;

public:
    EWalletPayment(string id, string tid, double a,
        string provider, string wallet,
        string code, double fee = 0);

    // Getter
    string getWalletProvider() const;
    string getWalletID() const;
    string getTransactionCode() const;

    // Kiem tra tai khoan vi va ma giao dich
    bool verifyWallet() const;
    bool confirmTransaction() const;

    // Xu ly thanh toan vi dien tu
    PaymentResult processPayment() override;

    // Hien thi thong tin vi dien tu
    void displayPayment() const override;
};

// =====================================================
// 9. LOP CHAU: MomoPayment
// =====================================================

class MomoPayment : public EWalletPayment {
private:
    string momoStatus;

public:
    MomoPayment(string id, string tid, double a,
        string account, string code);

    // Getter (tai su dung tu lop cha EWalletPayment de tranh trung lap)
    string getMomoAccount() const;
    string getMomoTransactionID() const;
    string getMomoStatus() const;

    // Kiem tra tai khoan va giao dich MoMo
    bool connectMomoAccount() const;
    bool verifyMomoAccount() const;
    bool confirmMomoTransaction() const;

    // Xu ly thanh toan MoMo
    PaymentResult processPayment() override;

    // Hien thi thong tin MoMo (khong in lap tai khoan/ma GD)
    void displayPayment() const override;
};

// =====================================================
// 10. LOP CHAU: ZaloPayPayment
// =====================================================

class ZaloPayPayment : public EWalletPayment {
private:
    string zaloPayStatus;

public:
    ZaloPayPayment(string id, string tid, double a,
        string account, string code);

    // Getter (tai su dung tu lop cha EWalletPayment de tranh trung lap)
    string getZaloPayAccount() const;
    string getZaloPayTransactionID() const;
    string getZaloPayStatus() const;

    // Kiem tra tai khoan va giao dich ZaloPay
    bool connectZaloPayAccount() const;
    bool verifyZaloPayAccount() const;
    bool confirmZaloPayTransaction() const;

    // Xu ly thanh toan ZaloPay
    PaymentResult processPayment() override;

    // Hien thi thong tin ZaloPay (khong in lap tai khoan/ma GD)
    void displayPayment() const override;
};

#endif
