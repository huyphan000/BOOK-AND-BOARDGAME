#define NOMINMAX
#include <windows.h>

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <iomanip>
#include <limits>
#include <cstdlib>

// Include cac file lop con da tach rieng
#include "ComicRentalFeeCalculator.h"
#include "ComicDamageFeeCalculator.h"
#include "BoardGameRentalFeeCalculator.h"
#include "BoardGameDamageFeeCalculator.h"

#include "CashAtCounter.h"
#include "QRBankTransfer.h"
#include "CreditCardPayment.h"
#include "MomoPayment.h"
#include "ZaloPayPayment.h"

using namespace std;

// ============================================================
// CAU TRUC DU LIEU
// ============================================================
struct ProductRecord {
    string id;
    string name;
    string status;
    string rentalAvailable;
    int quantity = 0;
    double rentalPrice = 0.0;
    double lateFeePerDay = 0.0;
    double damageFeeMinor = 0.0;
    double damageFeeMajor = 0.0;
    bool isComic = false;
};

struct RentalItem {
    ProductRecord product;
    int duration = 0;        // so thang (truyen) hoac so gio (board game)
    double rentalFee = 0.0;
    int lateDays = 0;
    DamageLevel damageLevel = NO_DAMAGE;
    double lateFee = 0.0;
    double damageFee = 0.0;
};

// ============================================================
// CAC HAM TIEN ICH DOC CSV & NHAP LIEU
// ============================================================
static vector<string> splitCSVLine(const string& line) {
    vector<string> fields;
    string field;
    bool insideQuotes = false;

    for (size_t i = 0; i < line.length(); ++i) {
        char c = line[i];
        if (c == '"') {
            if (insideQuotes && i + 1 < line.length() && line[i + 1] == '"') {
                field += '"';
                ++i;
            }
            else {
                insideQuotes = !insideQuotes;
            }
        }
        else if (c == ',' && !insideQuotes) {
            fields.push_back(field);
            field.clear();
        }
        else {
            field += c;
        }
    }
    fields.push_back(field);
    return fields;
}

double toDouble(const string& value) {
    if (value.empty()) return 0;
    try { return stod(value); }
    catch (...) { return 0; }
}

int toInt(const string& value) {
    if (value.empty()) return 0;
    try { return stoi(value); }
    catch (...) { return 0; }
}

vector<ProductRecord> readProductsFromCSV(const string& fileName, bool isComic) {
    vector<ProductRecord> products;
    ifstream file(fileName.c_str());

    if (!file.is_open()) {
        cout << "Khong the mo file: " << fileName << endl;
        return products;
    }

    string line;
    if (!getline(file, line)) {
        return products;
    }

    vector<string> headers = splitCSVLine(line);
    map<string, size_t> column;
    for (size_t i = 0; i < headers.size(); ++i) {
        if (i == 0 && headers[i].size() >= 3 &&
            (unsigned char)headers[i][0] == 0xEF &&
            (unsigned char)headers[i][1] == 0xBB &&
            (unsigned char)headers[i][2] == 0xBF) {
            headers[i] = headers[i].substr(3);
        }
        column[headers[i]] = i;
    }

    while (getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;

        vector<string> values = splitCSVLine(line);
        auto getValue = [&](const string& key) -> string {
            auto it = column.find(key);
            if (it == column.end() || it->second >= values.size()) return "";
            return values[it->second];
            };

        ProductRecord p;
        p.id = getValue("product_id");
        p.name = getValue("display_name");
        p.status = getValue("status");
        p.rentalAvailable = getValue("rental_available");
        p.quantity = toInt(getValue("quantity"));
        p.rentalPrice = toDouble(getValue("rental_price_vnd"));
        p.lateFeePerDay = toDouble(getValue("late_fee_vnd_per_day"));
        p.damageFeeMinor = toDouble(getValue("damage_fee_minor_vnd"));
        p.damageFeeMajor = toDouble(getValue("damage_fee_major_vnd"));
        p.isComic = isComic;

        if (!p.id.empty()) products.push_back(p);
    }

    file.close();
    return products;
}

vector<ProductRecord> getRentableProducts(const vector<ProductRecord>& allProducts) {
    vector<ProductRecord> result;
    for (const auto& p : allProducts) {
        if (p.rentalAvailable == "YES" && p.status == "AVAILABLE" && p.quantity > 0) {
            result.push_back(p);
        }
    }
    return result;
}

int inputInt(const string& message, int minValue, int maxValue) {
    int value;
    while (true) {
        cout << message;
        if (cin >> value && value >= minValue && value <= maxValue) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Du lieu khong hop le. Vui long nhap lai.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double inputDouble(const string& message, double minValue) {
    double value;
    while (true) {
        cout << message;
        if (cin >> value && value >= minValue) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "So tien khong hop le. Vui long nhap lai.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string inputString(const string& message) {
    string value;
    cout << message;
    getline(cin, value);
    return value;
}

int findProductByID(const vector<ProductRecord>& products, const string& id) {
    for (size_t i = 0; i < products.size(); ++i) {
        if (products[i].id == id) return static_cast<int>(i);
    }
    return -1;
}

void showProducts(const vector<ProductRecord>& products, bool isComic) {
    cout << "\n================ DANH SACH " << (isComic ? "TRUYEN TRANH" : "BOARD GAME") << " CO THE THUE ================\n";
    cout << left << setw(12) << "Ma SP"
        << setw(44) << "Ten san pham"
        << right << setw(15) << "Gia thue"
        << setw(12) << "So luong" << endl;
    cout << string(83, '-') << endl;

    for (const auto& p : products) {
        cout << left << setw(12) << p.id
            << setw(44) << p.name.substr(0, 42)
            << right << setw(15) << fixed << setprecision(0) << p.rentalPrice
            << setw(12) << p.quantity << endl;
    }
    cout << "\nDon vi gia thue: " << (isComic ? "VND/thang" : "VND/gio") << endl;
}

// ============================================================
// HAM THANH TOAN DUNG CHUNG (CHO CA TIEN THUE & PHU THU)
// ============================================================
Payment* executePaymentFlow(double amountToPay, const string& paymentTitle) {
    cout << "\n--- " << paymentTitle << " (" << amountToPay << " VND) ---\n";
    cout << "1. Tien mat tai quay\n";
    cout << "2. Chuyen khoan bang QR\n";
    cout << "3. Quet the tin dung (POS)\n";
    cout << "4. MoMo\n";
    cout << "5. ZaloPay\n";
    int paymentChoice = inputInt("Chon phuong thuc thanh toan: ", 1, 5);

    string paymentID = inputString("Nhap ma thanh toan (VD: PM01): ");
    string transactionID = inputString("Nhap ma giao dich (VD: TX01): ");
    string paymentDate = inputString("Nhap ngay thanh toan (VD: 28/12/2026): ");

    Payment* payment = nullptr;

    if (paymentChoice == 1) {
        double received = inputDouble("Nhap so tien khach dua: ", 0);
        string counterID = inputString("Nhap ma quay: ");
        string staffID = inputString("Nhap ma nhan vien: ");
        string cashierName = inputString("Nhap ten thu ngan: ");
        payment = new CashAtCounter(paymentID, transactionID, amountToPay,
            received, counterID, staffID, cashierName);
    }
    else if (paymentChoice == 2) {
        string bankName = inputString("Nhap ten ngan hang: ");
        string reference = inputString("Nhap ma tham chieu giao dich: ");
        string account = inputString("Nhap so tai khoan: ");
        string content = inputString("Nhap noi dung chuyen khoan: ");
        QRBankTransfer* qrPayment = new QRBankTransfer(
            paymentID, transactionID, amountToPay, bankName, reference, account, "", content);
        string autoQR = qrPayment->generateQRCode();
        cout << "-> Ma QR tu dong sinh: " << autoQR << endl;
        payment = qrPayment;
    }
    else if (paymentChoice == 3) {
        string bankName = inputString("Nhap ngan hang phat hanh the: ");
        string reference = inputString("Nhap ma tham chieu / hoa don POS: ");
        string holder = inputString("Nhap ten chu the (VD: NGUYEN VAN A): ");
        string last4 = inputString("Nhap 4 so cuoi cua the: ");
        string cardType = inputString("Nhap loai the (Visa/MasterCard/JCB): ");
        string posID = inputString("Nhap ma may POS (VD: POS01): ");
        payment = new CreditCardPayment(paymentID, transactionID, amountToPay,
            bankName, reference, holder, last4, cardType, posID);
    }
    else if (paymentChoice == 4) {
        string account = inputString("Nhap tai khoan MoMo: ");
        string code = inputString("Nhap ma giao dich MoMo: ");
        payment = new MomoPayment(paymentID, transactionID, amountToPay, account, code);
    }
    else if (paymentChoice == 5) {
        string account = inputString("Nhap tai khoan ZaloPay: ");
        string code = inputString("Nhap ma giao dich ZaloPay: ");
        payment = new ZaloPayPayment(paymentID, transactionID, amountToPay, account, code);
    }

    if (payment != nullptr) {
        payment->setPaymentDate(paymentDate);
        PaymentResult result = payment->processPayment();
        cout << "\nKet qua: " << result.message << endl;
        payment->displayPayment();
    }

    return payment;
}

// ============================================================
// HAM MAIN
// ============================================================
int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    cout << fixed << setprecision(0);

    cout << "====================================================\n";
    cout << "    HE THONG QUAN LY THUE & TRA TRUYEN / BOARDGAME\n";
    cout << "====================================================\n";

    // Doc san du lieu tu 2 file CSV
    vector<ProductRecord> comicList = getRentableProducts(readProductsFromCSV("comic_books.csv", true));
    vector<ProductRecord> boardGameList = getRentableProducts(readProductsFromCSV("board_games.csv", false));

    if (comicList.empty() && boardGameList.empty()) {
        cout << "Khong doc duoc du lieu san pham nao. Chuong trinh ket thuc.\n";
        return 1;
    }

    // ========================================================
    // GIAI DOAN 1: CHON SAN PHAM & THOI HAN THUE
    // ========================================================
    vector<RentalItem> cart;
    bool addingMore = true;

    while (addingMore) {
        cout << "\n--- CHON LOAI SAN PHAM MUON THUE ---\n";
        cout << "1. Truyen tranh\n";
        cout << "2. Board game\n";
        int productType = inputInt("Lua chon cua ban: ", 1, 2);
        bool isComic = (productType == 1);

        vector<ProductRecord>& currentList = isComic ? comicList : boardGameList;
        if (currentList.empty()) {
            cout << "Hien khong co san pham loai nay de cho thue.\n";
            continue;
        }

        showProducts(currentList, isComic);
        string selectedID = inputString("Nhap ma san pham muon thue: ");
        int idx = findProductByID(currentList, selectedID);

        while (idx == -1) {
            cout << "Ma san pham khong ton tai hoac het hang.\n";
            selectedID = inputString("Vui long nhap lai ma san pham: ");
            idx = findProductByID(currentList, selectedID);
        }

        ProductRecord chosen = currentList[idx];
        int duration = 0;
        double rentalFee = 0;

        if (isComic) {
            duration = inputInt("Nhap so thang thue: ", 1, 120);
            ComicRentalFeeCalculator calc(
                chosen.rentalPrice, chosen.lateFeePerDay,
                chosen.damageFeeMinor, chosen.damageFeeMajor, duration, 0.08);
            rentalFee = calc.calculateRentalFee();
        }
        else {
            duration = inputInt("Nhap so gio thue: ", 1, 720);
            BoardGameRentalFeeCalculator calc(
                chosen.rentalPrice, chosen.lateFeePerDay,
                chosen.damageFeeMinor, chosen.damageFeeMajor, duration, 0.08);
            rentalFee = calc.calculateRentalFee();
        }

        RentalItem item{ chosen, duration, rentalFee, 0, NO_DAMAGE, 0, 0 };
        cart.push_back(item);

        // Tru tam so luong ton kho trong phien giao dich
        currentList[idx].quantity -= 1;

        cout << "-> Da them \"" << chosen.name << "\" vao gio (" << rentalFee << " VND).\n";
        string more = inputString("Khach co muon thue them san pham khac? (Y/N): ");
        addingMore = (more == "Y" || more == "y");
    }

    // Tinh tong tien thue ban dau
    FeeCalculator feeHelper(0.08);
    double totalRentalSubtotal = 0;

    cout << "\n==================== HOA DON THUE BAN DAU ====================\n";
    for (size_t i = 0; i < cart.size(); ++i) {
        cout << i + 1 << ". [" << cart[i].product.id << "] " << cart[i].product.name
            << " | Thoi han: " << cart[i].duration << (cart[i].product.isComic ? " thang" : " gio")
            << " | Gia: " << cart[i].rentalFee << " VND\n";
        totalRentalSubtotal += cart[i].rentalFee;
    }

    double rentalVAT = feeHelper.calculateVAT(totalRentalSubtotal);
    double rentalFinalPayable = feeHelper.calculateFinalPayable(totalRentalSubtotal);

    cout << "--------------------------------------------------------------\n";
    cout << "Tam tinh tien thue:      " << totalRentalSubtotal << " VND\n";
    cout << "VAT (8%):                " << rentalVAT << " VND\n";
    cout << "TONG TIEN PHAI TRA:      " << rentalFinalPayable << " VND\n";
    cout << "==============================================================\n";

    // Thanh toan tien thue
    Payment* initialPayment = executePaymentFlow(rentalFinalPayable, "THANH TOAN TIEN THUE");
    if (initialPayment == nullptr || initialPayment->getStatus() != PAID) {
        cout << "\nGiao dich thue chua duoc thanh toan. Ket thuc chuong trinh.\n";
        delete initialPayment;
        return 0;
    }

    // Tuy chon hoan tien neu khach doi y huy don ngay sau khi thanh toan
    string cancelAns = inputString("\nKhach co muon huy don va hoan tien ngay khong? (Y/N): ");
    if (cancelAns == "Y" || cancelAns == "y") {
        double deduction = inputDouble("Nhap khoan phi khau tru (0 neu hoan 100%): ", 0);
        double refundVal = feeHelper.calculateRefundAmount(initialPayment->getTotalAmount(), deduction);
        PaymentResult rf = initialPayment->refundPayment();
        cout << rf.message << " So tien hoan lai: " << refundVal << " VND.\n";
        initialPayment->displayPayment();
        delete initialPayment;
        return 0;
    }

    // ========================================================
    // GIAI DOAN 2: TRA SAN PHAM & TINH PHI TRE HAN / HU HONG
    // ========================================================
    cout << "\n====================================================\n";
    cout << "           GIAI DOAN TRA SAN PHAM\n";
    cout << "====================================================\n";

    double totalPenaltySubtotal = 0;

    for (size_t i = 0; i < cart.size(); ++i) {
        RentalItem& item = cart[i];
        cout << "\n[" << i + 1 << "/" << cart.size() << "] Kiem tra san pham: "
            << item.product.name << " (" << item.product.id << ")\n";

        item.lateDays = inputInt("  Nhap so ngay tre han (0 neu dung han): ", 0, 3650);

        cout << "  Tinh trang khi tra:\n";
        cout << "    0. Khong hu hong\n";
        cout << "    1. Hu hong nhe (Phi: " << item.product.damageFeeMinor << " VND)\n";
        cout << "    2. Hu hong nang (Phi: " << item.product.damageFeeMajor << " VND)\n";
        int dmgChoice = inputInt("  Lua chon: ", 0, 2);

        if (dmgChoice == 1) item.damageLevel = MINOR_DAMAGE;
        else if (dmgChoice == 2) item.damageLevel = MAJOR_DAMAGE;
        else item.damageLevel = NO_DAMAGE;

        if (item.product.isComic) {
            ComicDamageFeeCalculator dmgCalc(
                item.product.rentalPrice, item.product.lateFeePerDay,
                item.product.damageFeeMinor, item.product.damageFeeMajor,
                item.damageLevel, 0.08);
            item.lateFee = dmgCalc.calculateLateFee(item.lateDays, item.product.lateFeePerDay);
            item.damageFee = dmgCalc.calculateDamageFee();
            totalPenaltySubtotal += dmgCalc.calculateSubtotal(0, item.lateFee, item.damageFee);
        }
        else {
            BoardGameDamageFeeCalculator dmgCalc(
                item.product.rentalPrice, item.product.lateFeePerDay,
                item.product.damageFeeMinor, item.product.damageFeeMajor,
                item.damageLevel, 0.08);
            item.lateFee = dmgCalc.calculateLateFee(item.lateDays, item.product.lateFeePerDay);
            item.damageFee = dmgCalc.calculateDamageFee();
            totalPenaltySubtotal += dmgCalc.calculateSubtotal(0, item.lateFee, item.damageFee);
        }
    }

    // In bien lai tra hang
    cout << "\n==================== BIEN LAI TRA SAN PHAM ===================\n";
    for (size_t i = 0; i < cart.size(); ++i) {
        cout << i + 1 << ". " << cart[i].product.name
            << " | Tre: " << cart[i].lateDays << " ngay (" << cart[i].lateFee << " VND)"
            << " | Hu hong: " << cart[i].damageFee << " VND\n";
    }
    cout << "--------------------------------------------------------------\n";

    if (totalPenaltySubtotal <= 0) {
        cout << "Tat ca san pham duoc tra dung han va nguyen ven!\n";
        cout << "Khong phat sinh chi phi them. Cam on quy khach!\n";
    }
    else {
        double penaltyVAT = feeHelper.calculateVAT(totalPenaltySubtotal);
        double penaltyFinalPayable = feeHelper.calculateFinalPayable(totalPenaltySubtotal);

        cout << "Tong phi tre han + hu hong: " << totalPenaltySubtotal << " VND\n";
        cout << "VAT (8%):                   " << penaltyVAT << " VND\n";
        cout << "TONG PHU THU CAN THANH TOAN: " << penaltyFinalPayable << " VND\n";
        cout << "==============================================================\n";

        Payment* penaltyPayment = executePaymentFlow(penaltyFinalPayable, "THANH TOAN PHU THU TRA HANG");
        delete penaltyPayment;
    }

    delete initialPayment;
    cout << "\nHoan tat toan bo giao dich. Ket thuc chuong trinh.\n";
    return 0;
}