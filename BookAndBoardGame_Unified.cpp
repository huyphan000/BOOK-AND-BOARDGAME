// ============================================================================
// BOOK AND BOARDGAME STORE MANAGEMENT SYSTEM — FILE TỔNG HỢP (ALL-IN-ONE C++17)
// ============================================================================
// Tổng hợp đầy đủ 5 phân hệ OOP C++ từ dự án BOOK-AND-BOARDGAME-main:
//   PHẦN 1: Phân hệ Sản phẩm & Tồn kho (Product, Book/Game/Accessory, CSVReader, InventoryManager)
//   PHẦN 2: Phân hệ Nhân viên (Staff, Cashier, InventoryClerk, SalesAssistant, StoreManager, StaffRoster)
//   PHẦN 3: Phân hệ Khách hàng (Date, IRenewable, Customer, 6 lớp khách cá nhân & đối tác)
//   PHẦN 4: Phân hệ Đánh giá & Phản hồi (Feedback, 8 lớp đánh giá, RewardSystem, FeedbackManager)
//   PHẦN 5: Phân hệ Tính phí & Thanh toán (FeeCalculator, Comic/BoardGame Fee, Payment, 5 phương thức)
//   PHẦN 6: Hệ thống dữ liệu dùng chung (StoreSystem) & Tích hợp liên kết 5 phân hệ
//   PHẦN 7: 5 Menu phân hệ đầy đủ (hoạt động trên cùng dữ liệu chung của cửa hàng)
//   PHẦN 8: Luồng nghiệp vụ liên kết (Thuê/Mua -> Kho -> KH -> NV -> Thanh toán -> Đánh giá, Trả đồ, Dashboard)
//   PHẦN 9: Hàm main() — Menu tổng điều hướng
//
// Cách biên dịch (MinGW / UCRT64 / GCC / Clang):
//   g++ -std=c++17 -O2 BookAndBoardGame_Unified.cpp -o BookAndBoardGame_Unified.exe
// Chạy chương trình (đặt comic_books.csv và board_games.csv cùng thư mục):
//   .\BookAndBoardGame_Unified.exe
// ============================================================================

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <ctime>
#include <exception>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <memory>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

using namespace std;


// ============================================================================
// PHẦN 1: PHÂN HỆ SẢN PHẨM & TỒN KHO (Product_and_InventoryManager)
// ============================================================================

// --- [Product_and_InventoryManager\Product.h] ---
// 1. Giao dien chuan hoa hien thi va dinh danh thong tin san pham
class IProductInfo {
public:
    virtual void display() const = 0;
    virtual std::string getProductType() const = 0;
    virtual std::string getSummaryInfo() const = 0;
    virtual ~IProductInfo() = default;
};

// 2. Giao dien chuan hoa chinh sach chiet khau / uu dai (ho tro Da ke thua)
class IDiscountable {
public:
    virtual double getDiscountRate() const = 0;
    virtual double calculateDiscount(double amount) const = 0;
    virtual double getFinalPrice(double amount) const = 0;
    virtual ~IDiscountable() = default;
};

enum ProductStatus {
    AVAILABLE,    // Dang kinh doanh / con hang trong kho
    OUT_OF_STOCK, // Tam het hang trong kho (quantity == 0)
    DAMAGED       // San pham bi hu hong / ngung phuc vu
};

// 3. Lop cha truu tuong Product (ke thua IProductInfo)
class Product : public IProductInfo {
private:
    std::string productID;
    ProductStatus status;

protected:
    std::string name;
    double basePrice;
    int quantity;
    double lateFeePerDay;
    double replacementCost;

public:
    Product(std::string id, std::string n, double price, int qty,
            ProductStatus s = AVAILABLE, double lateFee = 0.0,
            double replaceCost = -1.0);

    // Getter
    std::string getProductID() const;
    std::string getName() const;
    double getPrice() const;
    double getBasePrice() const;
    int getQuantity() const;
    ProductStatus getStatus() const;
    double getLateFeePerDay() const;
    double getReplacementCost() const;

    // Setter (kiem tra du lieu hop le)
    bool setName(const std::string& n);
    bool setPrice(double price);
    bool setBasePrice(double price);
    bool setQuantity(int qty);
    bool setLateFeePerDay(double fee);
    bool setReplacementCost(double cost);
    bool setStatus(ProductStatus s);

    // Nghiep vu ton kho & trang thai
    bool isAvailable(int requestedQty = 1) const;
    bool increaseStock(int amount);
    bool decreaseStock(int amount);
    std::string getStatusText() const;

    // Cai dat IProductInfo
    void display() const override;
    std::string getSummaryInfo() const override;

    // Ham thuan ao bat buoc lop con ghi de
    std::string getProductType() const override = 0;
    virtual double calculateRentalFee(int duration) const = 0;
    virtual double calculatePurchaseFee(int qty) const = 0;

    virtual ~Product();
};

// --- [Product_and_InventoryManager\ProductTypes.h] ---
// =====================================================================
// NHANH 1: SACH / TRUYEN / TIEU THUYET
// =====================================================================

// 4. Lop trung gian nhom Sach / Truyen / Tieu thuyet
class BookProduct : public Product {
protected:
    std::string author;
    std::string publisher;
    std::string genre;

public:
    BookProduct(std::string id, std::string n, double price, int qty, ProductStatus s,
                std::string a, std::string pub, std::string g,
                double lateFee = 0.0, double replaceCost = -1.0);

    std::string getAuthor() const;
    std::string getPublisher() const;
    std::string getGenre() const;

    bool setAuthor(const std::string& a);
    bool setPublisher(const std::string& pub);
    bool setGenre(const std::string& g);

    bool validateBookInfo() const;
    void display() const override;
    virtual ~BookProduct();
};

// 7. ComicBook: Truyen tranh le theo tap
class ComicBook : public BookProduct {
protected:
    int volume;
    double rentalPrice;
    double purchasePrice;

public:
    ComicBook(std::string id, std::string n, int qty, ProductStatus s,
              std::string a, std::string pub, std::string g,
              int vol, double rentPrice, double buyPrice,
              double lateFee = 0.0, double replaceCost = -1.0);

    int getVolume() const;
    double getRentalPrice() const;
    double getPurchasePrice() const;

    bool setVolume(int vol);
    bool setRentalPrice(double rentPrice);
    bool setPurchasePrice(double buyPrice);

    std::string getProductType() const override;
    double calculateRentalFee(int months) const override;
    double calculatePurchaseFee(int qty) const override;
    void display() const override;
    virtual ~ComicBook();
};

// 8. MangaSet: Tron bo truyen tranh (Da ke thua BookProduct + IDiscountable)
class MangaSet : public BookProduct, public IDiscountable {
private:
    int totalVolumes;
    double bundleDiscount;
    double rentalPrice;

public:
    MangaSet(std::string id, std::string n, double totalBasePrice, int qty, ProductStatus s,
             std::string a, std::string pub, std::string g,
             int totalVols, double discountRate, double rentPrice,
             double lateFee = 0.0, double replaceCost = -1.0);

    int getTotalVolumes() const;
    double getBundleDiscount() const;
    double getRentalPrice() const;
    bool setBundleDiscount(double discountRate);

    double getDiscountRate() const override;
    double calculateDiscount(double amount) const override;
    double getFinalPrice(double amount) const override;

    double calculateBundleDiscount() const;
    double calculateBundlePrice() const;

    std::string getProductType() const override;
    double calculatePurchaseFee(int qty) const override;
    double calculateRentalFee(int months) const override;
    void display() const override;
    virtual ~MangaSet();
};

// 9. LightNovel: Tieu thuyet nhe co minh hoa
class LightNovel : public BookProduct {
private:
    int pageCount;
    std::string translator;
    double rentalPrice;
    double purchasePrice;

public:
    LightNovel(std::string id, std::string n, int qty, ProductStatus s,
               std::string a, std::string pub, std::string g,
               int pages, std::string trans, double rentPrice, double buyPrice,
               double lateFee = 0.0, double replaceCost = -1.0);

    int getPageCount() const;
    std::string getTranslator() const;
    double getRentalPrice() const;
    double getPurchasePrice() const;

    bool setPageCount(int pages);
    bool setTranslator(const std::string& trans);
    bool setRentalPrice(double rentPrice);
    bool setPurchasePrice(double buyPrice);

    std::string getProductType() const override;
    double calculateRentalFee(int months) const override;
    double calculatePurchaseFee(int qty) const override;
    void display() const override;
    virtual ~LightNovel();
};

// 14. StandardComic: Truyen tranh an ban pho thong
class StandardComic : public ComicBook {
private:
    bool isReprint;

public:
    StandardComic(std::string id, std::string n, int qty, ProductStatus s,
                  std::string a, std::string pub, std::string g,
                  int vol, double rentPrice, double buyPrice,
                  bool reprint = false,
                  double lateFee = 0.0, double replaceCost = -1.0);

    bool getIsReprint() const;
    bool setIsReprint(bool reprint);

    std::string getProductType() const override;
    void display() const override;
    virtual ~StandardComic();
};

// 15. CollectorComic: Truyen tranh ban gioi han / suu tam (Da ke thua)
class CollectorComic : public ComicBook, public IDiscountable {
private:
    std::string editionCode;
    double depositFee;
    double memberDiscount;

public:
    CollectorComic(std::string id, std::string n, int qty, ProductStatus s,
                   std::string a, std::string pub, std::string g,
                   int vol, double rentPrice, double buyPrice,
                   std::string edCode, double deposit, double memDiscount = 0.10,
                   double lateFee = 0.0, double replaceCost = -1.0);

    std::string getEditionCode() const;
    double getDepositFee() const;
    double getMemberDiscount() const;

    bool setEditionCode(const std::string& edCode);
    bool setDepositFee(double deposit);
    bool setMemberDiscount(double memDiscount);

    double getDiscountRate() const override;
    double calculateDiscount(double amount) const override;
    double getFinalPrice(double amount) const override;

    std::string getProductType() const override;
    double calculateRentalFee(int months) const override;
    double calculatePurchaseFee(int qty) const override;
    void display() const override;
    virtual ~CollectorComic();
};

// =====================================================================
// NHANH 2: TRO CHOI (BOARD GAME / CARD GAME)
// =====================================================================

// 5. Lop trung gian nhom Tro choi
class GameProduct : public Product {
protected:
    std::string publisher;
    int minPlayers;
    int maxPlayers;
    int playTime;
    int minAge;

public:
    GameProduct(std::string id, std::string n, double price, int qty, ProductStatus s,
                std::string pub, int minP, int maxP, int timeH, int age,
                double lateFee = 0.0, double replaceCost = -1.0);

    std::string getPublisher() const;
    int getMinPlayers() const;
    int getMaxPlayers() const;
    int getPlayTime() const;
    int getMinAge() const;

    bool setPublisher(const std::string& pub);
    bool setPlayerRange(int minP, int maxP);
    bool setPlayTime(int timeH);
    bool setMinAge(int age);

    virtual bool checkPlayerLimit(int playerCount) const;
    bool isAgeSuitable(int age) const;
    void display() const override;
    virtual ~GameProduct();
};

// 10. BoardGame: Tro choi ban co tieu chuan (chi cho thue theo gio)
class BoardGame : public GameProduct {
protected:
    double hourlyRate;

public:
    BoardGame(std::string id, std::string n, int qty, ProductStatus s,
              std::string pub, int minP, int maxP, int timeH, int age,
              double rate, double lateFee = 0.0, double replaceCost = -1.0);

    double getHourlyRate() const;
    bool setHourlyRate(double rate);

    std::string getProductType() const override;
    double calculateRentalFee(int hours) const override;
    double calculatePurchaseFee(int qty) const override;
    bool checkPlayerLimit(int playerCount) const override;
    void display() const override;
    virtual ~BoardGame();
};

// 11. CardGame: Tro choi the bai (Da ke thua GameProduct + IDiscountable)
class CardGame : public GameProduct, public IDiscountable {
private:
    int cardCount;
    std::string cardCategory;
    double hourlyRate;

public:
    CardGame(std::string id, std::string n, int qty, ProductStatus s,
             std::string pub, int minP, int maxP, int timeH, int age,
             int cards, std::string category, double rate,
             double lateFee = 0.0, double replaceCost = -1.0);

    int getCardCount() const;
    std::string getCardCategory() const;
    double getHourlyRate() const;

    bool setCardCount(int cards);
    bool setHourlyRate(double rate);

    double getDiscountRate() const override;
    double calculateDiscount(double amount) const override;
    double getFinalPrice(double amount) const override;

    std::string getProductType() const override;
    double calculateRentalFee(int hours) const override;
    double calculatePurchaseFee(int qty) const override;
    void display() const override;
    virtual ~CardGame();
};

// 16. StrategyBoardGame: Board game chien thuat chuyen sau
class StrategyBoardGame : public BoardGame {
private:
    int complexityLevel;
    double guideFee;

public:
    StrategyBoardGame(std::string id, std::string n, int qty, ProductStatus s,
                      std::string pub, int minP, int maxP, int timeH, int age,
                      double rate, int complexity = 3, double gFee = 15000.0,
                      double lateFee = 0.0, double replaceCost = -1.0);

    int getComplexityLevel() const;
    double getGuideFee() const;

    bool setComplexityLevel(int complexity);
    bool setGuideFee(double gFee);

    std::string getProductType() const override;
    double calculateRentalFee(int hours) const override;
    void display() const override;
    virtual ~StrategyBoardGame();
};

// 17. PartyBoardGame: Board game nhom / tiec tung (Da ke thua)
class PartyBoardGame : public BoardGame, public IDiscountable {
private:
    bool teamBased;
    double groupDiscountRate;

public:
    PartyBoardGame(std::string id, std::string n, int qty, ProductStatus s,
                   std::string pub, int minP, int maxP, int timeH, int age,
                   double rate, bool isTeamBased = true, double discountRate = 0.15,
                   double lateFee = 0.0, double replaceCost = -1.0);

    bool isTeamBased() const;
    double getGroupDiscountRate() const;

    bool setTeamBased(bool isTeamBased);
    bool setGroupDiscountRate(double discountRate);

    double getDiscountRate() const override;
    double calculateDiscount(double amount) const override;
    double getFinalPrice(double amount) const override;

    std::string getProductType() const override;
    double calculateRentalFee(int hours) const override;
    void display() const override;
    virtual ~PartyBoardGame();
};

// =====================================================================
// NHANH 3: PHU KIEN (CHI BAN DUT, KHONG CHO THUE)
// =====================================================================

// 6. Lop trung gian nhom Phu kien
class AccessoryProduct : public Product {
protected:
    std::string brand;
    std::string material;
    int warrantyMonths;

public:
    AccessoryProduct(std::string id, std::string n, double price, int qty, ProductStatus s,
                     std::string br, std::string mat, int warranty = 0,
                     double lateFee = 0.0, double replaceCost = -1.0);

    std::string getBrand() const;
    std::string getMaterial() const;
    int getWarrantyMonths() const;

    bool setBrand(const std::string& br);
    bool setMaterial(const std::string& mat);
    bool setWarrantyMonths(int months);
    bool hasWarranty() const;

    double calculateRentalFee(int duration) const override;
    void display() const override;

    std::string getProductType() const override = 0;
    double calculatePurchaseFee(int qty) const override = 0;
    virtual ~AccessoryProduct();
};

// 12. CardSleeve: Bao boc bao ve the bai
class CardSleeve : public AccessoryProduct {
private:
    std::string sleeveSize;
    int packCount;

public:
    CardSleeve(std::string id, std::string n, double pricePerPack, int qty, ProductStatus s,
               std::string br, std::string mat, int warranty,
               std::string sizeStr, int sheetsPerPack,
               double lateFee = 0.0, double replaceCost = -1.0);

    std::string getSleeveSize() const;
    int getPackCount() const;

    bool setSleeveSize(const std::string& sizeStr);
    bool setPackCount(int sheetsPerPack);

    std::string getProductType() const override;
    double calculatePurchaseFee(int packs) const override;
    void display() const override;
    virtual ~CardSleeve();
};

// 13. DiceSet: Bo xuc xac chuyen dung
class DiceSet : public AccessoryProduct {
private:
    int diceCount;
    std::string diceType;

public:
    DiceSet(std::string id, std::string n, double pricePerSet, int qty, ProductStatus s,
            std::string br, std::string mat, int warranty,
            int count, std::string typeStr,
            double lateFee = 0.0, double replaceCost = -1.0);

    int getDiceCount() const;
    std::string getDiceType() const;

    bool setDiceCount(int count);
    bool setDiceType(const std::string& typeStr);

    std::string getProductType() const override;
    double calculatePurchaseFee(int sets) const override;
    void display() const override;
    virtual ~DiceSet();
};

// --- [Product_and_InventoryManager\CSVReader.h] ---
// =====================================================================
// LOP CO SO DOC DU LIEU CSV DUNG CHUNG CHO TOAN NHOM: CSVReader
// =====================================================================
class CSVReader {
protected:
    std::string catKhoangTrang(const std::string& s) const;
    std::vector<std::string> tachDongCSV(std::string line) const;
    int timCot(const std::vector<std::string>& tenCot, const std::string& ten) const;
    std::string layGiaTri(const std::vector<std::string>& cot,
                          const std::vector<std::string>& tenCot,
                          const std::string& ten) const;
    int docSo(const std::string& s, int macDinh = 0) const;
    double docSoThuc(const std::string& s, double macDinh = 0.0) const;
    bool docToanBoCSV(const std::string& tenFile,
                      std::vector<std::string>& header,
                      std::vector<std::vector<std::string>>& rows) const;

public:
    CSVReader() = default;
    virtual ~CSVReader() = default;
};

// --- [Product_and_InventoryManager\InventoryManager.h] ---
// 18. InventoryManager (lop thu 19 tinh ca CSVReader)
class InventoryManager : public CSVReader {
private:
    std::map<std::string, Product*> stockMap;
    std::map<std::string, int> reservedQuantity;

    ProductStatus docTrangThai(const std::string& s) const;
    bool chuaTuKhoa(const std::string& chuoi, const std::string& tuKhoa) const;
    double docPhiTreHan(const std::vector<std::string>& cot,
                        const std::vector<std::string>& header) const;

public:
    InventoryManager() = default;
    ~InventoryManager() override = default;

    bool registerProduct(Product* product);
    void registerProducts(const std::vector<Product*>& danhSach);
    Product* findProduct(const std::string& productID) const;
    bool checkStock(const std::string& productID, int requestedQty = 1) const;
    bool reserveStock(const std::string& productID, int qty);
    bool releaseStock(const std::string& productID, int qty);
    bool increaseStock(const std::string& productID, int qty);
    bool decreaseStock(const std::string& productID, int qty);

    int countByType(const std::string& productType) const;
    int getReservedCount(const std::string& productID) const;
    std::size_t getTotalTrackedProducts() const;

    bool docFileComicBooks(const std::string& tenFile,
                           std::vector<Product*>& danhSach,
                           bool taoThemMangaSet = true);
    bool docFileBoardGames(const std::string& tenFile,
                           std::vector<Product*>& danhSach);
    bool docTatCaSanPham(const std::string& fileComic,
                         const std::string& fileBoardGame,
                         std::vector<Product*>& danhSach,
                         bool taoThemMangaSet = true);
};

// --- [Product_and_InventoryManager\Product.cpp] ---
Product::Product(string id, string n, double price, int qty,
                 ProductStatus s, double lateFee, double replaceCost) {
    productID = id;
    name = n.empty() ? "Chua dat ten" : n;
    basePrice = (price >= 0.0) ? price : 0.0;
    quantity = (qty >= 0) ? qty : 0;
    lateFeePerDay = (lateFee >= 0.0) ? lateFee : 0.0;
    replacementCost = (replaceCost >= 0.0) ? replaceCost : basePrice;

    if (s == DAMAGED) {
        status = DAMAGED;
    } else {
        status = (quantity > 0) ? AVAILABLE : OUT_OF_STOCK;
    }
}

string Product::getProductID() const { return productID; }
string Product::getName() const { return name; }
double Product::getPrice() const { return basePrice; }
double Product::getBasePrice() const { return basePrice; }
int Product::getQuantity() const { return quantity; }
ProductStatus Product::getStatus() const { return status; }
double Product::getLateFeePerDay() const { return lateFeePerDay; }
double Product::getReplacementCost() const { return replacementCost; }

bool Product::setName(const string& n) {
    if (n.empty()) return false;
    name = n;
    return true;
}

bool Product::setPrice(double price) {
    if (price < 0.0) return false;
    basePrice = price;
    return true;
}

bool Product::setBasePrice(double price) {
    return setPrice(price);
}

bool Product::setQuantity(int qty) {
    if (qty < 0) return false;
    quantity = qty;
    if (status != DAMAGED) {
        status = (quantity > 0) ? AVAILABLE : OUT_OF_STOCK;
    }
    return true;
}

bool Product::setLateFeePerDay(double fee) {
    if (fee < 0.0) return false;
    lateFeePerDay = fee;
    return true;
}

bool Product::setReplacementCost(double cost) {
    if (cost < 0.0) return false;
    replacementCost = cost;
    return true;
}

bool Product::setStatus(ProductStatus s) {
    if (s == AVAILABLE && quantity <= 0) {
        status = OUT_OF_STOCK;
        return false;
    }
    status = s;
    return true;
}

bool Product::isAvailable(int requestedQty) const {
    if (requestedQty <= 0) return false;
    return (status != DAMAGED) && (quantity >= requestedQty);
}

bool Product::increaseStock(int amount) {
    if (amount <= 0) return false;
    quantity += amount;
    if (status == OUT_OF_STOCK) {
        status = AVAILABLE;
    }
    return true;
}

bool Product::decreaseStock(int amount) {
    if (amount <= 0 || status == DAMAGED || quantity < amount) {
        return false;
    }
    quantity -= amount;
    if (quantity == 0) {
        status = OUT_OF_STOCK;
    }
    return true;
}

string Product::getStatusText() const {
    if (status == AVAILABLE) return "AVAILABLE";
    if (status == OUT_OF_STOCK) return "OUT_OF_STOCK";
    return "DAMAGED";
}

void Product::display() const {
    cout << " Loai san pham: " << getProductType() << endl;
    cout << " Ma san pham: " << productID << " | Ten: " << name << endl;
    cout << " Gia co so: " << basePrice << " VND | So luong ton: " << quantity
         << " | Trang thai: " << getStatusText() << endl;
    cout << " Phi tre han/ngay: " << lateFeePerDay
         << " VND | Chi phi den bu: " << replacementCost << " VND" << endl;
}

string Product::getSummaryInfo() const {
    return "[" + productID + "] " + name + " (" + getProductType() + " - " + getStatusText() + ")";
}

Product::~Product() {}

// --- [Product_and_InventoryManager\ProductTypes.cpp] ---
// =====================================================================
// BookProduct
// =====================================================================
BookProduct::BookProduct(string id, string n, double price, int qty, ProductStatus s,
                         string a, string pub, string g,
                         double lateFee, double replaceCost)
    : Product(id, n, price, qty, s, lateFee, replaceCost) {
    author = a;
    publisher = pub;
    genre = g;
}

string BookProduct::getAuthor() const { return author; }
string BookProduct::getPublisher() const { return publisher; }
string BookProduct::getGenre() const { return genre; }

bool BookProduct::setAuthor(const string& a) {
    if (a.empty()) return false;
    author = a;
    return true;
}

bool BookProduct::setPublisher(const string& pub) {
    if (pub.empty()) return false;
    publisher = pub;
    return true;
}

bool BookProduct::setGenre(const string& g) {
    if (g.empty()) return false;
    genre = g;
    return true;
}

bool BookProduct::validateBookInfo() const {
    return !getProductID().empty() &&
           !name.empty() &&
           !author.empty() &&
           !publisher.empty() &&
           !genre.empty();
}

void BookProduct::display() const {
    Product::display();
    cout << " Tac gia: " << author << " | NXB: " << publisher << endl;
    cout << " The loai: " << genre << endl;
}

BookProduct::~BookProduct() {}

// =====================================================================
// ComicBook
// =====================================================================
ComicBook::ComicBook(string id, string n, int qty, ProductStatus s,
                     string a, string pub, string g,
                     int vol, double rentPrice, double buyPrice,
                     double lateFee, double replaceCost)
    : BookProduct(id, n, buyPrice, qty, s, a, pub, g, lateFee, replaceCost) {
    volume = (vol > 0) ? vol : 1;
    rentalPrice = (rentPrice >= 0.0) ? rentPrice : 0.0;
    purchasePrice = (buyPrice >= 0.0) ? buyPrice : 0.0;
}

int ComicBook::getVolume() const { return volume; }
double ComicBook::getRentalPrice() const { return rentalPrice; }
double ComicBook::getPurchasePrice() const { return purchasePrice; }

bool ComicBook::setVolume(int vol) {
    if (vol <= 0) return false;
    volume = vol;
    return true;
}

bool ComicBook::setRentalPrice(double rentPrice) {
    if (rentPrice < 0.0) return false;
    rentalPrice = rentPrice;
    return true;
}

bool ComicBook::setPurchasePrice(double buyPrice) {
    if (buyPrice < 0.0) return false;
    purchasePrice = buyPrice;
    basePrice = buyPrice;
    return true;
}

string ComicBook::getProductType() const {
    return "ComicBook";
}

double ComicBook::calculateRentalFee(int months) const {
    if (months <= 0) return 0.0;
    return rentalPrice * months;
}

double ComicBook::calculatePurchaseFee(int qty) const {
    if (qty <= 0) return 0.0;
    return purchasePrice * qty;
}

void ComicBook::display() const {
    BookProduct::display();
    cout << " So tap: Tap " << volume << endl;
    cout << " Gia thue/thang: " << rentalPrice
         << " VND | Gia mua/cuon: " << purchasePrice << " VND" << endl;
}

ComicBook::~ComicBook() {}

// =====================================================================
// MangaSet
// =====================================================================
MangaSet::MangaSet(string id, string n, double totalBasePrice, int qty, ProductStatus s,
                   string a, string pub, string g,
                   int totalVols, double discountRate, double rentPrice,
                   double lateFee, double replaceCost)
    : BookProduct(id, n, totalBasePrice, qty, s, a, pub, g, lateFee, replaceCost) {
    totalVolumes = (totalVols > 0) ? totalVols : 1;
    if (discountRate < 0.0) bundleDiscount = 0.0;
    else if (discountRate > 0.9) bundleDiscount = 0.9;
    else bundleDiscount = discountRate;
    rentalPrice = (rentPrice >= 0.0) ? rentPrice : 0.0;
}

int MangaSet::getTotalVolumes() const { return totalVolumes; }
double MangaSet::getBundleDiscount() const { return bundleDiscount; }
double MangaSet::getRentalPrice() const { return rentalPrice; }

bool MangaSet::setBundleDiscount(double discountRate) {
    if (discountRate < 0.0 || discountRate > 0.9) return false;
    bundleDiscount = discountRate;
    return true;
}

double MangaSet::getDiscountRate() const {
    return bundleDiscount;
}

double MangaSet::calculateDiscount(double amount) const {
    if (amount <= 0.0) return 0.0;
    return amount * bundleDiscount;
}

double MangaSet::getFinalPrice(double amount) const {
    if (amount <= 0.0) return 0.0;
    return amount - calculateDiscount(amount);
}

double MangaSet::calculateBundleDiscount() const {
    return calculateDiscount(basePrice);
}

double MangaSet::calculateBundlePrice() const {
    return getFinalPrice(basePrice);
}

string MangaSet::getProductType() const {
    return "MangaSet";
}

double MangaSet::calculatePurchaseFee(int qty) const {
    if (qty <= 0) return 0.0;
    return getFinalPrice(basePrice * qty);
}

double MangaSet::calculateRentalFee(int months) const {
    if (months <= 0) return 0.0;
    return getFinalPrice(rentalPrice * months);
}

void MangaSet::display() const {
    BookProduct::display();
    cout << " Tong so tap: " << totalVolumes << " tap | Chiet khau tron bo: "
         << (bundleDiscount * 100.0) << "%" << endl;
    cout << " Gia mua bo sau giam: " << calculateBundlePrice()
         << " VND | Gia thue bo/thang: " << calculateRentalFee(1) << " VND" << endl;
}

MangaSet::~MangaSet() {}

// =====================================================================
// LightNovel
// =====================================================================
LightNovel::LightNovel(string id, string n, int qty, ProductStatus s,
                       string a, string pub, string g,
                       int pages, string trans, double rentPrice, double buyPrice,
                       double lateFee, double replaceCost)
    : BookProduct(id, n, buyPrice, qty, s, a, pub, g, lateFee, replaceCost) {
    pageCount = (pages > 0) ? pages : 100;
    translator = trans.empty() ? "Chua cap nhat" : trans;
    rentalPrice = (rentPrice >= 0.0) ? rentPrice : 0.0;
    purchasePrice = (buyPrice >= 0.0) ? buyPrice : 0.0;
}

int LightNovel::getPageCount() const { return pageCount; }
string LightNovel::getTranslator() const { return translator; }
double LightNovel::getRentalPrice() const { return rentalPrice; }
double LightNovel::getPurchasePrice() const { return purchasePrice; }

bool LightNovel::setPageCount(int pages) {
    if (pages <= 0) return false;
    pageCount = pages;
    return true;
}

bool LightNovel::setTranslator(const string& trans) {
    if (trans.empty()) return false;
    translator = trans;
    return true;
}

bool LightNovel::setRentalPrice(double rentPrice) {
    if (rentPrice < 0.0) return false;
    rentalPrice = rentPrice;
    return true;
}

bool LightNovel::setPurchasePrice(double buyPrice) {
    if (buyPrice < 0.0) return false;
    purchasePrice = buyPrice;
    basePrice = buyPrice;
    return true;
}

string LightNovel::getProductType() const {
    return "LightNovel";
}

double LightNovel::calculateRentalFee(int months) const {
    if (months <= 0) return 0.0;
    return rentalPrice * months;
}

double LightNovel::calculatePurchaseFee(int qty) const {
    if (qty <= 0) return 0.0;
    return purchasePrice * qty;
}

void LightNovel::display() const {
    BookProduct::display();
    cout << " Dich gia: " << translator << " | So trang: " << pageCount << " trang" << endl;
    cout << " Gia thue/thang: " << rentalPrice
         << " VND | Gia mua/cuon: " << purchasePrice << " VND" << endl;
}

LightNovel::~LightNovel() {}

// =====================================================================
// StandardComic
// =====================================================================
StandardComic::StandardComic(string id, string n, int qty, ProductStatus s,
                             string a, string pub, string g,
                             int vol, double rentPrice, double buyPrice,
                             bool reprint, double lateFee, double replaceCost)
    : ComicBook(id, n, qty, s, a, pub, g, vol, rentPrice, buyPrice, lateFee, replaceCost) {
    isReprint = reprint;
}

bool StandardComic::getIsReprint() const { return isReprint; }

bool StandardComic::setIsReprint(bool reprint) {
    isReprint = reprint;
    return true;
}

string StandardComic::getProductType() const {
    return "StandardComic";
}

void StandardComic::display() const {
    ComicBook::display();
    cout << " Phien ban phat hanh: " << (isReprint ? "Ban tai ban" : "Ban in pho thong") << endl;
}

StandardComic::~StandardComic() {}

// =====================================================================
// CollectorComic
// =====================================================================
CollectorComic::CollectorComic(string id, string n, int qty, ProductStatus s,
                               string a, string pub, string g,
                               int vol, double rentPrice, double buyPrice,
                               string edCode, double deposit, double memDiscount,
                               double lateFee, double replaceCost)
    : ComicBook(id, n, qty, s, a, pub, g, vol, rentPrice, buyPrice, lateFee, replaceCost) {
    editionCode = edCode.empty() ? "COLLECTOR-ED" : edCode;
    depositFee = (deposit >= 0.0) ? deposit : (buyPrice * 0.5);
    if (memDiscount < 0.0) memberDiscount = 0.0;
    else if (memDiscount > 0.5) memberDiscount = 0.5;
    else memberDiscount = memDiscount;
}

string CollectorComic::getEditionCode() const { return editionCode; }
double CollectorComic::getDepositFee() const { return depositFee; }
double CollectorComic::getMemberDiscount() const { return memberDiscount; }

bool CollectorComic::setEditionCode(const string& edCode) {
    if (edCode.empty()) return false;
    editionCode = edCode;
    return true;
}

bool CollectorComic::setDepositFee(double deposit) {
    if (deposit < 0.0) return false;
    depositFee = deposit;
    return true;
}

bool CollectorComic::setMemberDiscount(double memDiscount) {
    if (memDiscount < 0.0 || memDiscount > 0.5) return false;
    memberDiscount = memDiscount;
    return true;
}

double CollectorComic::getDiscountRate() const {
    return memberDiscount;
}

double CollectorComic::calculateDiscount(double amount) const {
    if (amount <= 0.0) return 0.0;
    return amount * memberDiscount;
}

double CollectorComic::getFinalPrice(double amount) const {
    if (amount <= 0.0) return 0.0;
    return amount - calculateDiscount(amount);
}

string CollectorComic::getProductType() const {
    return "CollectorComic";
}

double CollectorComic::calculateRentalFee(int months) const {
    if (months <= 0) return 0.0;
    return getFinalPrice(rentalPrice * months) + depositFee;
}

double CollectorComic::calculatePurchaseFee(int qty) const {
    if (qty <= 0) return 0.0;
    return getFinalPrice(purchasePrice * qty);
}

void CollectorComic::display() const {
    ComicBook::display();
    cout << " Ma an ban suu tam: " << editionCode
         << " | Tien coc thue: " << depositFee
         << " VND | Uu dai hoi vien: " << (memberDiscount * 100.0) << "%" << endl;
}

CollectorComic::~CollectorComic() {}

// =====================================================================
// GameProduct
// =====================================================================
GameProduct::GameProduct(string id, string n, double price, int qty, ProductStatus s,
                         string pub, int minP, int maxP, int timeH, int age,
                         double lateFee, double replaceCost)
    : Product(id, n, price, qty, s, lateFee, replaceCost) {
    publisher = pub;
    minPlayers = (minP >= 1) ? minP : 1;
    maxPlayers = (maxP >= minPlayers) ? maxP : minPlayers;
    playTime = (timeH > 0) ? timeH : 1;
    minAge = (age >= 0) ? age : 0;
}

string GameProduct::getPublisher() const { return publisher; }
int GameProduct::getMinPlayers() const { return minPlayers; }
int GameProduct::getMaxPlayers() const { return maxPlayers; }
int GameProduct::getPlayTime() const { return playTime; }
int GameProduct::getMinAge() const { return minAge; }

bool GameProduct::setPublisher(const string& pub) {
    if (pub.empty()) return false;
    publisher = pub;
    return true;
}

bool GameProduct::setPlayerRange(int minP, int maxP) {
    if (minP < 1 || maxP < minP) return false;
    minPlayers = minP;
    maxPlayers = maxP;
    return true;
}

bool GameProduct::setPlayTime(int timeH) {
    if (timeH <= 0) return false;
    playTime = timeH;
    return true;
}

bool GameProduct::setMinAge(int age) {
    if (age < 0) return false;
    minAge = age;
    return true;
}

bool GameProduct::checkPlayerLimit(int playerCount) const {
    return playerCount >= minPlayers && playerCount <= maxPlayers;
}

bool GameProduct::isAgeSuitable(int age) const {
    return age >= minAge;
}

void GameProduct::display() const {
    Product::display();
    cout << " Nha xuat ban: " << publisher << endl;
    cout << " So nguoi choi: " << minPlayers << " - " << maxPlayers
         << " | Thoi gian choi: " << playTime << " gio | Tuoi toi thieu: " << minAge << "+" << endl;
}

GameProduct::~GameProduct() {}

// =====================================================================
// BoardGame
// =====================================================================
BoardGame::BoardGame(string id, string n, int qty, ProductStatus s,
                     string pub, int minP, int maxP, int timeH, int age,
                     double rate, double lateFee, double replaceCost)
    : GameProduct(id, n, rate, qty, s, pub, minP, maxP, timeH, age, lateFee, replaceCost) {
    hourlyRate = (rate >= 0.0) ? rate : 0.0;
}

double BoardGame::getHourlyRate() const { return hourlyRate; }

bool BoardGame::setHourlyRate(double rate) {
    if (rate < 0.0) return false;
    hourlyRate = rate;
    basePrice = rate;
    return true;
}

string BoardGame::getProductType() const {
    return "BoardGame";
}

double BoardGame::calculateRentalFee(int hours) const {
    if (hours <= 0) return 0.0;
    return hourlyRate * hours;
}

double BoardGame::calculatePurchaseFee(int) const {
    return 0.0;
}

bool BoardGame::checkPlayerLimit(int playerCount) const {
    return GameProduct::checkPlayerLimit(playerCount);
}

void BoardGame::display() const {
    GameProduct::display();
    cout << " Gia thue theo gio: " << hourlyRate << " VND/gio (Chi cho thue)" << endl;
}

BoardGame::~BoardGame() {}

// =====================================================================
// CardGame
// =====================================================================
CardGame::CardGame(string id, string n, int qty, ProductStatus s,
                   string pub, int minP, int maxP, int timeH, int age,
                   int cards, string category, double rate,
                   double lateFee, double replaceCost)
    : GameProduct(id, n, rate, qty, s, pub, minP, maxP, timeH, age, lateFee, replaceCost) {
    cardCount = (cards > 0) ? cards : 52;
    cardCategory = category.empty() ? "The bai tieu chuan" : category;
    hourlyRate = (rate >= 0.0) ? rate : 0.0;
}

int CardGame::getCardCount() const { return cardCount; }
string CardGame::getCardCategory() const { return cardCategory; }
double CardGame::getHourlyRate() const { return hourlyRate; }

bool CardGame::setCardCount(int cards) {
    if (cards <= 0) return false;
    cardCount = cards;
    return true;
}

bool CardGame::setHourlyRate(double rate) {
    if (rate < 0.0) return false;
    hourlyRate = rate;
    basePrice = rate;
    return true;
}

double CardGame::getDiscountRate() const {
    return 0.10;
}

double CardGame::calculateDiscount(double amount) const {
    if (amount <= 0.0) return 0.0;
    return amount * getDiscountRate();
}

double CardGame::getFinalPrice(double amount) const {
    if (amount <= 0.0) return 0.0;
    return amount - calculateDiscount(amount);
}

string CardGame::getProductType() const {
    return "CardGame";
}

double CardGame::calculateRentalFee(int hours) const {
    if (hours <= 0) return 0.0;
    double rawTotal = hourlyRate * hours;
    return (hours >= 3) ? getFinalPrice(rawTotal) : rawTotal;
}

double CardGame::calculatePurchaseFee(int) const {
    return 0.0;
}

void CardGame::display() const {
    GameProduct::display();
    cout << " Loai the bai: " << cardCategory << " | So la bai: " << cardCount << " la" << endl;
    cout << " Gia thue theo gio: " << hourlyRate
         << " VND/gio (Giam " << (getDiscountRate() * 100.0) << "% khi thue >= 3 gio)" << endl;
}

CardGame::~CardGame() {}

// =====================================================================
// StrategyBoardGame
// =====================================================================
StrategyBoardGame::StrategyBoardGame(string id, string n, int qty, ProductStatus s,
                                     string pub, int minP, int maxP, int timeH, int age,
                                     double rate, int complexity, double gFee,
                                     double lateFee, double replaceCost)
    : BoardGame(id, n, qty, s, pub, minP, maxP, timeH, age, rate, lateFee, replaceCost) {
    if (complexity < 1) complexityLevel = 1;
    else if (complexity > 5) complexityLevel = 5;
    else complexityLevel = complexity;
    guideFee = (gFee >= 0.0) ? gFee : 0.0;
}

int StrategyBoardGame::getComplexityLevel() const { return complexityLevel; }
double StrategyBoardGame::getGuideFee() const { return guideFee; }

bool StrategyBoardGame::setComplexityLevel(int complexity) {
    if (complexity < 1 || complexity > 5) return false;
    complexityLevel = complexity;
    return true;
}

bool StrategyBoardGame::setGuideFee(double gFee) {
    if (gFee < 0.0) return false;
    guideFee = gFee;
    return true;
}

string StrategyBoardGame::getProductType() const {
    return "StrategyBoardGame";
}

double StrategyBoardGame::calculateRentalFee(int hours) const {
    if (hours <= 0) return 0.0;
    double total = hourlyRate * hours;
    if (complexityLevel >= 4) {
        total += guideFee;
    }
    return total;
}

void StrategyBoardGame::display() const {
    BoardGame::display();
    cout << " Do kho chien thuat: " << complexityLevel << "/5"
         << " | Phu thu huong dan luat: "
         << ((complexityLevel >= 4) ? guideFee : 0.0) << " VND" << endl;
}

StrategyBoardGame::~StrategyBoardGame() {}

// =====================================================================
// PartyBoardGame
// =====================================================================
PartyBoardGame::PartyBoardGame(string id, string n, int qty, ProductStatus s,
                               string pub, int minP, int maxP, int timeH, int age,
                               double rate, bool isTeamBased, double discountRate,
                               double lateFee, double replaceCost)
    : BoardGame(id, n, qty, s, pub, minP, maxP, timeH, age, rate, lateFee, replaceCost) {
    teamBased = isTeamBased;
    if (discountRate < 0.0) groupDiscountRate = 0.0;
    else if (discountRate > 0.5) groupDiscountRate = 0.5;
    else groupDiscountRate = discountRate;
}

bool PartyBoardGame::isTeamBased() const { return teamBased; }
double PartyBoardGame::getGroupDiscountRate() const { return groupDiscountRate; }

bool PartyBoardGame::setTeamBased(bool isTeamBased) {
    teamBased = isTeamBased;
    return true;
}

bool PartyBoardGame::setGroupDiscountRate(double discountRate) {
    if (discountRate < 0.0 || discountRate > 0.5) return false;
    groupDiscountRate = discountRate;
    return true;
}

double PartyBoardGame::getDiscountRate() const {
    return groupDiscountRate;
}

double PartyBoardGame::calculateDiscount(double amount) const {
    if (amount <= 0.0) return 0.0;
    return amount * groupDiscountRate;
}

double PartyBoardGame::getFinalPrice(double amount) const {
    if (amount <= 0.0) return 0.0;
    return amount - calculateDiscount(amount);
}

string PartyBoardGame::getProductType() const {
    return "PartyBoardGame";
}

double PartyBoardGame::calculateRentalFee(int hours) const {
    if (hours <= 0) return 0.0;
    double rawTotal = hourlyRate * hours;
    return (hours >= 2) ? getFinalPrice(rawTotal) : rawTotal;
}

void PartyBoardGame::display() const {
    BoardGame::display();
    cout << " Che do choi: " << (teamBased ? "Chia phe / Dong doi" : "Ca nhan vui nhon")
         << " | Uu dai thue >= 2 gio: " << (groupDiscountRate * 100.0) << "%" << endl;
}

PartyBoardGame::~PartyBoardGame() {}

// =====================================================================
// AccessoryProduct
// =====================================================================
AccessoryProduct::AccessoryProduct(string id, string n, double price, int qty, ProductStatus s,
                                   string br, string mat, int warranty,
                                   double lateFee, double replaceCost)
    : Product(id, n, price, qty, s, lateFee, replaceCost) {
    brand = br.empty() ? "No Brand" : br;
    material = mat.empty() ? "Tieu chuan" : mat;
    warrantyMonths = (warranty >= 0) ? warranty : 0;
}

string AccessoryProduct::getBrand() const { return brand; }
string AccessoryProduct::getMaterial() const { return material; }
int AccessoryProduct::getWarrantyMonths() const { return warrantyMonths; }

bool AccessoryProduct::setBrand(const string& br) {
    if (br.empty()) return false;
    brand = br;
    return true;
}

bool AccessoryProduct::setMaterial(const string& mat) {
    if (mat.empty()) return false;
    material = mat;
    return true;
}

bool AccessoryProduct::setWarrantyMonths(int months) {
    if (months < 0) return false;
    warrantyMonths = months;
    return true;
}

bool AccessoryProduct::hasWarranty() const {
    return warrantyMonths > 0;
}

double AccessoryProduct::calculateRentalFee(int) const {
    return 0.0;
}

void AccessoryProduct::display() const {
    Product::display();
    cout << " Thuong hieu: " << brand << " | Chat lieu: " << material
         << " | Bao hanh: " << warrantyMonths << " thang" << endl;
}

AccessoryProduct::~AccessoryProduct() {}

// =====================================================================
// CardSleeve
// =====================================================================
CardSleeve::CardSleeve(string id, string n, double pricePerPack, int qty, ProductStatus s,
                       string br, string mat, int warranty,
                       string sizeStr, int sheetsPerPack,
                       double lateFee, double replaceCost)
    : AccessoryProduct(id, n, pricePerPack, qty, s, br, mat, warranty, lateFee, replaceCost) {
    sleeveSize = sizeStr.empty() ? "63.5x88mm" : sizeStr;
    packCount = (sheetsPerPack > 0) ? sheetsPerPack : 50;
}

string CardSleeve::getSleeveSize() const { return sleeveSize; }
int CardSleeve::getPackCount() const { return packCount; }

bool CardSleeve::setSleeveSize(const string& sizeStr) {
    if (sizeStr.empty()) return false;
    sleeveSize = sizeStr;
    return true;
}

bool CardSleeve::setPackCount(int sheetsPerPack) {
    if (sheetsPerPack <= 0) return false;
    packCount = sheetsPerPack;
    return true;
}

string CardSleeve::getProductType() const {
    return "CardSleeve";
}

double CardSleeve::calculatePurchaseFee(int packs) const {
    if (packs <= 0) return 0.0;
    return basePrice * packs;
}

void CardSleeve::display() const {
    AccessoryProduct::display();
    cout << " Kich co sleeve: " << sleeveSize << " | Quy cach: " << packCount << " to/goi" << endl;
    cout << " Gia ban: " << basePrice << " VND/goi (Chi ban dut)" << endl;
}

CardSleeve::~CardSleeve() {}

// =====================================================================
// DiceSet
// =====================================================================
DiceSet::DiceSet(string id, string n, double pricePerSet, int qty, ProductStatus s,
                 string br, string mat, int warranty,
                 int count, string typeStr,
                 double lateFee, double replaceCost)
    : AccessoryProduct(id, n, pricePerSet, qty, s, br, mat, warranty, lateFee, replaceCost) {
    diceCount = (count > 0) ? count : 7;
    diceType = typeStr.empty() ? "7-piece Polyhedral" : typeStr;
}

int DiceSet::getDiceCount() const { return diceCount; }
string DiceSet::getDiceType() const { return diceType; }

bool DiceSet::setDiceCount(int count) {
    if (count <= 0) return false;
    diceCount = count;
    return true;
}

bool DiceSet::setDiceType(const string& typeStr) {
    if (typeStr.empty()) return false;
    diceType = typeStr;
    return true;
}

string DiceSet::getProductType() const {
    return "DiceSet";
}

double DiceSet::calculatePurchaseFee(int sets) const {
    if (sets <= 0) return 0.0;
    return basePrice * sets;
}

void DiceSet::display() const {
    AccessoryProduct::display();
    cout << " Loai xuc xac: " << diceType << " | So vien/bo: " << diceCount << " vien" << endl;
    cout << " Gia ban: " << basePrice << " VND/bo (Chi ban dut)" << endl;
}

DiceSet::~DiceSet() {}

// --- [Product_and_InventoryManager\CSVReader.cpp] ---
string CSVReader::catKhoangTrang(const string& s) const {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) {
        return "";
    }
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

vector<string> CSVReader::tachDongCSV(string line) const {
    if (line.size() >= 3 &&
        static_cast<unsigned char>(line[0]) == 0xEF &&
        static_cast<unsigned char>(line[1]) == 0xBB &&
        static_cast<unsigned char>(line[2]) == 0xBF) {
        line = line.substr(3);
    }

    vector<string> cot;
    string chuoi = "";
    bool trongNgoac = false;

    for (size_t i = 0; i < line.length(); i++) {
        char c = line[i];
        if (c == '\r') {
            continue;
        }

        if (c == '"') {
            if (trongNgoac && i + 1 < line.length() && line[i + 1] == '"') {
                chuoi += '"';
                i++;
            } else {
                trongNgoac = !trongNgoac;
            }
        } else if (c == ',' && !trongNgoac) {
            cot.push_back(chuoi);
            chuoi = "";
        } else {
            chuoi += c;
        }
    }

    cot.push_back(chuoi);
    return cot;
}

int CSVReader::timCot(const vector<string>& tenCot, const string& ten) const {
    string mucTieu = catKhoangTrang(ten);
    for (size_t i = 0; i < tenCot.size(); i++) {
        if (catKhoangTrang(tenCot[i]) == mucTieu) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

string CSVReader::layGiaTri(const vector<string>& cot,
                            const vector<string>& tenCot,
                            const string& ten) const {
    int viTri = timCot(tenCot, ten);
    if (viTri < 0 || static_cast<size_t>(viTri) >= cot.size()) {
        return "";
    }
    return catKhoangTrang(cot[static_cast<size_t>(viTri)]);
}

int CSVReader::docSo(const string& s, int macDinh) const {
    string clean = catKhoangTrang(s);
    if (clean.empty()) {
        return macDinh;
    }
    try {
        return stoi(clean);
    } catch (...) {
        return macDinh;
    }
}

double CSVReader::docSoThuc(const string& s, double macDinh) const {
    string clean = catKhoangTrang(s);
    if (clean.empty()) {
        return macDinh;
    }
    try {
        return stod(clean);
    } catch (...) {
        return macDinh;
    }
}

bool CSVReader::docToanBoCSV(const string& tenFile,
                             vector<string>& header,
                             vector<vector<string>>& rows) const {
    header.clear();
    rows.clear();

    ifstream file(tenFile);
    if (!file.is_open()) {
        return false;
    }

    string line;
    bool daDocHeader = false;
    while (getline(file, line)) {
        if (catKhoangTrang(line).empty()) {
            continue;
        }
        if (!daDocHeader) {
            header = tachDongCSV(line);
            daDocHeader = true;
        } else {
            rows.push_back(tachDongCSV(line));
        }
    }

    file.close();
    return daDocHeader;
}

// --- [Product_and_InventoryManager\InventoryManager.cpp] ---
ProductStatus InventoryManager::docTrangThai(const string& s) const {
    string clean = catKhoangTrang(s);
    if (clean == "DAMAGED") return DAMAGED;
    if (clean == "OUT_OF_STOCK") return OUT_OF_STOCK;
    return AVAILABLE;
}

bool InventoryManager::chuaTuKhoa(const string& chuoi, const string& tuKhoa) const {
    return chuoi.find(tuKhoa) != string::npos;
}

double InventoryManager::docPhiTreHan(const vector<string>& cot,
                                      const vector<string>& header) const {
    string lateStr = layGiaTri(cot, header, "late_fee_per_day_vnd");
    if (lateStr.empty()) lateStr = layGiaTri(cot, header, "late_fee_vnd_per_day");
    if (lateStr.empty()) lateStr = layGiaTri(cot, header, "late_fee_vnd");
    return docSoThuc(lateStr, 0.0);
}

bool InventoryManager::registerProduct(Product* product) {
    if (product == nullptr || product->getProductID().empty()) {
        return false;
    }
    stockMap[product->getProductID()] = product;
    if (reservedQuantity.find(product->getProductID()) == reservedQuantity.end()) {
        reservedQuantity[product->getProductID()] = 0;
    }
    return true;
}

void InventoryManager::registerProducts(const vector<Product*>& danhSach) {
    for (Product* p : danhSach) {
        registerProduct(p);
    }
}

Product* InventoryManager::findProduct(const string& productID) const {
    auto it = stockMap.find(productID);
    if (it == stockMap.end()) return nullptr;
    return it->second;
}

bool InventoryManager::checkStock(const string& productID, int requestedQty) const {
    Product* p = findProduct(productID);
    if (p == nullptr) return false;
    return p->isAvailable(requestedQty);
}

bool InventoryManager::reserveStock(const string& productID, int qty) {
    Product* p = findProduct(productID);
    if (p == nullptr || qty <= 0) return false;
    if (!p->decreaseStock(qty)) return false;
    reservedQuantity[productID] += qty;
    return true;
}

bool InventoryManager::releaseStock(const string& productID, int qty) {
    Product* p = findProduct(productID);
    if (p == nullptr || qty <= 0) return false;
    auto it = reservedQuantity.find(productID);
    if (it == reservedQuantity.end() || it->second < qty) return false;
    if (!p->increaseStock(qty)) return false;
    it->second -= qty;
    return true;
}

bool InventoryManager::increaseStock(const string& productID, int qty) {
    Product* p = findProduct(productID);
    if (p == nullptr) return false;
    return p->increaseStock(qty);
}

bool InventoryManager::decreaseStock(const string& productID, int qty) {
    Product* p = findProduct(productID);
    if (p == nullptr) return false;
    return p->decreaseStock(qty);
}

int InventoryManager::countByType(const string& productType) const {
    int count = 0;
    for (const auto& entry : stockMap) {
        if (entry.second != nullptr && entry.second->getProductType() == productType) {
            count++;
        }
    }
    return count;
}

int InventoryManager::getReservedCount(const string& productID) const {
    auto it = reservedQuantity.find(productID);
    if (it == reservedQuantity.end()) return 0;
    return it->second;
}

size_t InventoryManager::getTotalTrackedProducts() const {
    return stockMap.size();
}

bool InventoryManager::docFileComicBooks(const string& tenFile,
                                         vector<Product*>& danhSach,
                                         bool taoThemMangaSet) {
    vector<string> header;
    vector<vector<string>> rows;
    if (!docToanBoCSV(tenFile, header, rows)) {
        return false;
    }

    struct SeriesAccumulator {
        string author;
        string publisher;
        string genre;
        int volCount = 0;
        int minQty = 999999;
        double sumBuyPrice = 0.0;
        double sumRentPrice = 0.0;
        double sumLateFee = 0.0;
        double sumReplaceCost = 0.0;
    };
    map<string, SeriesAccumulator> seriesMap;

    for (const auto& cot : rows) {
        string id = layGiaTri(cot, header, "product_id");
        if (id.empty()) continue;

        string name = layGiaTri(cot, header, "display_name");
        string series = layGiaTri(cot, header, "series_title");
        int qty = docSo(layGiaTri(cot, header, "quantity"), 0);
        ProductStatus st = docTrangThai(layGiaTri(cot, header, "status"));
        string author = layGiaTri(cot, header, "author");
        string genre = layGiaTri(cot, header, "genre");
        int vol = docSo(layGiaTri(cot, header, "volume"), 1);
        string pub = layGiaTri(cot, header, "publisher");
        string edition = layGiaTri(cot, header, "edition");
        int pubYear = docSo(layGiaTri(cot, header, "publication_year"), 0);
        string mfgDate = layGiaTri(cot, header, "manufacture_date");
        int mfgYear = (mfgDate.size() >= 4) ? docSo(mfgDate.substr(0, 4), 0) : 0;

        double rent = docSoThuc(layGiaTri(cot, header, "rental_price_vnd"), 0.0);
        double buy = docSoThuc(layGiaTri(cot, header, "purchase_price_vnd"), 0.0);
        double lateFee = docPhiTreHan(cot, header);

        string repStr = layGiaTri(cot, header, "replacement_cost_vnd");
        double replaceCost = repStr.empty() ? -1.0 : docSoThuc(repStr, -1.0);

        bool laBanSuuTam =
            chuaTuKhoa(name, "Collector") || chuaTuKhoa(name, "Limited") ||
            chuaTuKhoa(name, "Đặc biệt") || chuaTuKhoa(name, "Dac biet") ||
            chuaTuKhoa(name, "Giới hạn") || chuaTuKhoa(name, "Gioi han") ||
            chuaTuKhoa(edition, "Collector") || chuaTuKhoa(edition, "Limited") ||
            chuaTuKhoa(edition, "Đặc biệt") || chuaTuKhoa(edition, "Giới hạn") ||
            (buy >= 75000.0);

        if (laBanSuuTam) {
            string edCode = "COL-" + id;
            double deposit = (buy > 0.0) ? (buy * 0.5) : 30000.0;
            danhSach.push_back(new CollectorComic(
                id, name, qty, st, author, pub, genre, vol, rent, buy,
                edCode, deposit, 0.10, lateFee, replaceCost
            ));
        } else {
            bool laTaiBan =
                chuaTuKhoa(edition, "Tái bản") || chuaTuKhoa(edition, "Tai ban") ||
                chuaTuKhoa(edition, "Reprint") ||
                (pubYear > 0 && mfgYear > 0 && (mfgYear - pubYear >= 10));
            danhSach.push_back(new StandardComic(
                id, name, qty, st, author, pub, genre, vol, rent, buy,
                laTaiBan, lateFee, replaceCost
            ));
        }

        if (taoThemMangaSet && !series.empty()) {
            SeriesAccumulator& acc = seriesMap[series];
            acc.author = author;
            acc.publisher = pub;
            acc.genre = genre;
            acc.volCount++;
            acc.minQty = min(acc.minQty, qty);
            acc.sumBuyPrice += buy;
            acc.sumRentPrice += rent;
            acc.sumLateFee += lateFee;
            acc.sumReplaceCost += (replaceCost >= 0.0 ? replaceCost : buy);
        }
    }

    if (taoThemMangaSet) {
        int setIndex = 1;
        for (const auto& entry : seriesMap) {
            const string& seriesTitle = entry.first;
            const SeriesAccumulator& acc = entry.second;
            if (acc.volCount >= 2) {
                string prefix = (setIndex < 10) ? "00" : ((setIndex < 100) ? "0" : "");
                string setID = "MS" + prefix + to_string(setIndex);
                string setName = "Bo " + seriesTitle + " (" + to_string(acc.volCount) + " tap)";
                int setQty = (acc.minQty == 999999) ? 0 : acc.minQty;
                double setLateFee = (acc.sumLateFee > 0.0) ? (acc.sumLateFee / acc.volCount) * 2.0 : 0.0;
                danhSach.push_back(new MangaSet(
                    setID, setName, acc.sumBuyPrice, setQty, AVAILABLE,
                    acc.author, acc.publisher, acc.genre,
                    acc.volCount, 0.15, acc.sumRentPrice, setLateFee, acc.sumReplaceCost
                ));
                setIndex++;
            }
        }
    }

    return true;
}

bool InventoryManager::docFileBoardGames(const string& tenFile,
                                         vector<Product*>& danhSach) {
    vector<string> header;
    vector<vector<string>> rows;
    if (!docToanBoCSV(tenFile, header, rows)) {
        return false;
    }

    for (const auto& cot : rows) {
        string id = layGiaTri(cot, header, "product_id");
        if (id.empty()) continue;

        string name = layGiaTri(cot, header, "display_name");
        int qty = docSo(layGiaTri(cot, header, "quantity"), 0);
        ProductStatus st = docTrangThai(layGiaTri(cot, header, "status"));
        string pub = layGiaTri(cot, header, "publisher");
        string cat = layGiaTri(cot, header, "category");
        string thm = layGiaTri(cot, header, "theme");
        string mech = layGiaTri(cot, header, "game_mechanics");
        int minP = docSo(layGiaTri(cot, header, "min_players"), 1);
        int maxP = docSo(layGiaTri(cot, header, "max_players"), minP);
        int timeH = docSo(layGiaTri(cot, header, "play_time_hours"), 1);
        int minAge = docSo(layGiaTri(cot, header, "min_age"), 0);
        int csvComplexity = docSo(layGiaTri(cot, header, "complexity_1_to_5"), 0);
        double rate = docSoThuc(layGiaTri(cot, header, "rental_price_vnd"), 0.0);
        double lateFee = docPhiTreHan(cot, header);

        string repStr = layGiaTri(cot, header, "replacement_cost_vnd");
        if (repStr.empty()) repStr = layGiaTri(cot, header, "reference_purchase_price_vnd");
        double replaceCost = repStr.empty() ? -1.0 : docSoThuc(repStr, -1.0);

        bool laCardGame =
            chuaTuKhoa(cat, "Thẻ bài") || chuaTuKhoa(thm, "Thẻ bài") ||
            chuaTuKhoa(cat, "The bai") || chuaTuKhoa(thm, "The bai") ||
            chuaTuKhoa(cat, "Card") || chuaTuKhoa(thm, "Card") ||
            chuaTuKhoa(cat, "Bài") || chuaTuKhoa(thm, "Bài") ||
            chuaTuKhoa(cat, "bài") || chuaTuKhoa(thm, "bài");

        bool laPartyGame =
            chuaTuKhoa(cat, "Tiệc") || chuaTuKhoa(thm, "Tiệc") ||
            chuaTuKhoa(cat, "Tiec") || chuaTuKhoa(thm, "Tiec") ||
            chuaTuKhoa(cat, "Party") || chuaTuKhoa(thm, "Party") ||
            chuaTuKhoa(cat, "Ẩn vai") || chuaTuKhoa(thm, "Ẩn vai") ||
            chuaTuKhoa(cat, "Bluff") || chuaTuKhoa(thm, "Bluff") ||
            (maxP >= 8);

        bool laStrategyGame =
            chuaTuKhoa(cat, "Chiến lược") || chuaTuKhoa(thm, "Chiến lược") ||
            chuaTuKhoa(cat, "Chien luoc") || chuaTuKhoa(thm, "Chien luoc") ||
            chuaTuKhoa(cat, "Strategy") || chuaTuKhoa(thm, "Strategy") ||
            chuaTuKhoa(cat, "Chiến thuật") || chuaTuKhoa(thm, "Chiến thuật") ||
            chuaTuKhoa(cat, "Kinh tế") || chuaTuKhoa(thm, "Kinh tế") ||
            (csvComplexity >= 3);

        if (laCardGame) {
            int defaultCards = chuaTuKhoa(cat, "bộ bài") ? 108 : 54;
            danhSach.push_back(new CardGame(
                id, name, qty, st, pub, minP, maxP, timeH, minAge,
                defaultCards, cat, rate, lateFee, replaceCost
            ));
        } else if (laPartyGame) {
            bool chiaDoi =
                chuaTuKhoa(cat, "Ẩn vai") || chuaTuKhoa(mech, "phe") ||
                chuaTuKhoa(cat, "từ ngữ") || chuaTuKhoa(cat, "vẽ") || (maxP >= 8);
            danhSach.push_back(new PartyBoardGame(
                id, name, qty, st, pub, minP, maxP, timeH, minAge,
                rate, chiaDoi, 0.15, lateFee, replaceCost
            ));
        } else if (laStrategyGame) {
            int complexity = csvComplexity;
            if (complexity <= 0) {
                if (chuaTuKhoa(cat, "nặng") || timeH >= 3) complexity = 5;
                else if (timeH >= 2) complexity = 4;
                else complexity = 3;
            }
            danhSach.push_back(new StrategyBoardGame(
                id, name, qty, st, pub, minP, maxP, timeH, minAge,
                rate, complexity, 15000.0, lateFee, replaceCost
            ));
        } else {
            danhSach.push_back(new BoardGame(
                id, name, qty, st, pub, minP, maxP, timeH, minAge,
                rate, lateFee, replaceCost
            ));
        }
    }

    return true;
}

bool InventoryManager::docTatCaSanPham(const string& fileComic,
                                       const string& fileBoardGame,
                                       vector<Product*>& danhSach,
                                       bool taoThemMangaSet) {
    size_t startIdx = danhSach.size();
    bool okComic = docFileComicBooks(fileComic, danhSach, taoThemMangaSet);
    bool okGame = docFileBoardGames(fileBoardGame, danhSach);
    for (size_t i = startIdx; i < danhSach.size(); i++) {
        registerProduct(danhSach[i]);
    }
    return okComic && okGame;
}

// ============================================================================
// PHẦN 2: PHÂN HỆ NHÂN VIÊN (Staff-Tach-Lop)
// ============================================================================

// --- [Staff-Tach-Lop\StaffException.h] ---
class StaffException : public runtime_error {
public:
    explicit StaffException(const string& message);
};

// --- [Staff-Tach-Lop\InputClosed.h] ---
// Báo cho main() khi luồng nhập đã đóng để chương trình thoát bình thường.
class InputClosed : public exception {
public:
    const char* what() const noexcept override;
};

// --- [Staff-Tach-Lop\StaffDate.h] ---
class StaffDate {
public:
    StaffDate(int day, int month, int year);
    static StaffDate today();
    int getDay() const;
    int getMonth() const;
    int getYear() const;
    string format() const;
    bool operator<(const StaffDate& other) const;
    bool operator==(const StaffDate& other) const;

private:
    static bool isLeap(int year);
    static int daysInMonth(int month, int year);
    int day_, month_, year_;
};

// --- [Staff-Tach-Lop\Staff.h] ---
enum class ShiftType { Morning, Afternoon, Evening };
enum class StoreArea { Comics, Boardgames, General };

string toString(ShiftType shift);
string toString(StoreArea area);

class Staff {
public:
    virtual ~Staff() = default;
    Staff(const Staff&) = delete;
    Staff& operator=(const Staff&) = delete;

    // [OOP] Trừu tượng: getRole() là hàm thuần ảo nên không thể tạo trực tiếp Staff.
    // Mỗi lớp nhân viên cụ thể phải cung cấp cách xác định chức vụ của mình.
    virtual string getRole() const = 0;
    // [OOP] Đa hình: mỗi lớp con có thể ghi đè display() để in thông tin riêng.
    virtual void display(ostream& os) const;

    // [OOP] Đóng gói: getter cho phép đọc, setter kiểm tra dữ liệu trước khi lưu.
    const string& getId() const;
    const string& getName() const;
    const string& getPhone() const;
    const StaffDate& getHireDate() const;
    double getBaseSalary() const;

    void setName(const string& name);
    void setPhone(const string& phone);
    void setBaseSalary(double salary);
    static string formatMoney(double amount);
    friend ostream& operator<<(ostream& os, const Staff& staff);

protected:
    Staff(const string& name, const string& phone, const StaffDate& date, double salary);
    // [OOP] Đóng gói: lớp con được gọi assignId(), còn mã bên ngoài không được gọi trực tiếp.
    void assignId(const string& prefix);

private:
    // [OOP] Đóng gói: private ngăn lớp con và mã bên ngoài sửa trực tiếp dữ liệu chung.
    string staffId_, name_, phone_;
    StaffDate hireDate_;
    double baseSalary_;
};

// --- [Staff-Tach-Lop\StaffUtils.h] ---
// Các quy tắc dùng chung cho phần nhập liệu và các lớp nhân viên.
namespace staff_utils {
    constexpr size_t STAFF_MAX_NAME_BYTES = 100;
    constexpr size_t STAFF_PHONE_LENGTH = 10;
    constexpr int CASHIER_MAX_COUNTER = 10;
    constexpr double SALES_MIN_TARGET = 1000000;

    string trimmed(const string& text);
    bool validPhone(const string& phone);
    void checkMoneyValue(double amount);
    void validate(ShiftType shift);
    void validate(StoreArea area);
}

using namespace staff_utils;

// --- [Staff-Tach-Lop\Cashier.h] ---
// [OOP] Kế thừa: thu ngân là một nhân viên, có thêm số quầy và ca làm.
class Cashier : public Staff {
public:
    Cashier(const string& name, const string& phone, const StaffDate& date,
            double salary, int counter, ShiftType shift);
    // [OOP] Đa hình: override giúp kiểm tra hai hàm này ghi đè đúng hàm ảo của Staff.
    string getRole() const override;
    void display(ostream& os) const override;

private:
    int counter_;
    ShiftType shift_;
};

// --- [Staff-Tach-Lop\InventoryClerk.h] ---
// [OOP] Kế thừa: nhân viên kho dùng dữ liệu chung của Staff và có thêm khu vực kho.
class InventoryClerk : public Staff {
public:
    InventoryClerk(const string& name, const string& phone, const StaffDate& date,
                   double salary, StoreArea area);
    // [OOP] Đa hình: ghi đè hai hàm ảo để hiển thị đúng thông tin nhân viên kho.
    string getRole() const override;
    void display(ostream& os) const override;

private:
    StoreArea area_;
};

// --- [Staff-Tach-Lop\SalesAssistant.h] ---
// [OOP] Kế thừa: nhân viên bán hàng bổ sung khu vực và chỉ tiêu doanh số.
class SalesAssistant : public Staff {
public:
    SalesAssistant(const string& name, const string& phone, const StaffDate& date,
                   double salary, StoreArea area, double target);
    // [OOP] Đa hình: ghi đè hai hàm ảo để hiển thị đúng thông tin nhân viên bán hàng.
    string getRole() const override;
    void display(ostream& os) const override;

private:
    StoreArea area_;
    double target_;
};

// --- [Staff-Tach-Lop\StoreManager.h] ---
// [OOP] Kế thừa: quản lý dùng lại các thuộc tính của Staff và có cách hiển thị riêng.
class StoreManager : public Staff {
public:
    StoreManager(const string& name, const string& phone, const StaffDate& date, double salary);
    // [OOP] Đa hình: ghi đè hai hàm ảo để hiển thị đúng thông tin quản lý cửa hàng.
    string getRole() const override;
    void display(ostream& os) const override;
};

// --- [Staff-Tach-Lop\StaffRoster.h] ---
class StaffRoster {
public:
    // Hàm mẫu cần có phần định nghĩa ở đây để các file khác có thể gọi hire<T>().
    template<class T, class... Args>
    T* hire(Args&&... args) {
        static_assert(is_base_of<Staff, T>::value && !is_abstract<T>::value,
                      "T phải là lớp nhân viên cụ thể kế thừa Staff");
        auto employee = make_unique<T>(forward<Args>(args)...);
        T* result = employee.get();
        staff_.push_back(move(employee));
        return result;
    }

    size_t size() const;
    // Các con trỏ trả về chỉ dùng khi nhân viên vẫn còn trong danh sách.
    Staff* findById(const string& id) const;
    vector<Staff*> findByName(const string& keyword) const;
    vector<Staff*> findByRole(const string& keyword) const;
    bool remove(const string& id);
    void displayAll(ostream& os = cout) const;

private:
    // [OOP] Đa hình: con trỏ kiểu Staff cho phép lưu cả bốn loại nhân viên cùng nhau.
    vector<unique_ptr<Staff>> staff_;
    // [OOP] Trừu tượng: người gọi chọn tìm theo tên hoặc chức vụ, lớp tự duyệt danh sách.
    vector<Staff*> search(const string& keyword, bool byRole) const;
};

// --- [Staff-Tach-Lop\StaffException.cpp] ---
StaffException::StaffException(const string& message) : runtime_error(message) {}

// --- [Staff-Tach-Lop\InputClosed.cpp] ---
const char* InputClosed::what() const noexcept {
    return "Đã kết thúc nhập liệu và thoát chương trình.";
}

// --- [Staff-Tach-Lop\StaffDate.cpp] ---
StaffDate::StaffDate(int day, int month, int year) : day_(day), month_(month), year_(year) {
    if (year < 1900 || year > 2100)
        throw StaffException("Năm không hợp lệ (chỉ nhận từ 1900 đến 2100)");
    if (month < 1 || month > 12)
        throw StaffException("Tháng không hợp lệ (phải từ 1 đến 12)");
    if (day < 1 || day > daysInMonth(month, year))
        throw StaffException("Ngày không hợp lệ: tháng này không có ngày " + to_string(day));
}

int StaffDate::getDay() const { return day_; }
int StaffDate::getMonth() const { return month_; }
int StaffDate::getYear() const { return year_; }

bool StaffDate::isLeap(int year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

int StaffDate::daysInMonth(int month, int year) {
    static const int days[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    return month == 2 && isLeap(year) ? 29 : days[month - 1];
}

StaffDate StaffDate::today() {
    time_t now = time(nullptr);
    tm t{};
#ifdef _MSC_VER
    if (localtime_s(&t, &now) != 0)
        throw StaffException("Không đọc được ngày hiện tại của hệ thống");
#else
    const tm* p = localtime(&now);
    if (!p) throw StaffException("Không đọc được ngày hiện tại của hệ thống");
    t = *p;
#endif
    return StaffDate(t.tm_mday, t.tm_mon + 1, t.tm_year + 1900);
}

string StaffDate::format() const {
    ostringstream os;
    os << setfill('0') << setw(2) << day_ << '/' << setw(2) << month_ << '/' << setw(4) << year_;
    return os.str();
}

bool StaffDate::operator<(const StaffDate& other) const {
    if (year_ != other.year_) return year_ < other.year_;
    if (month_ != other.month_) return month_ < other.month_;
    return day_ < other.day_;
}

bool StaffDate::operator==(const StaffDate& other) const {
    return year_ == other.year_ && month_ == other.month_ && day_ == other.day_;
}

// --- [Staff-Tach-Lop\StaffUtils.cpp] ---
namespace staff_utils {
    string trimmed(const string& text) {
        const auto first = text.find_first_not_of(" \t\r\n");
        if (first == string::npos) return "";
        return text.substr(first, text.find_last_not_of(" \t\r\n") - first + 1);
    }

    bool validPhone(const string& phone) {
        return phone.size() == STAFF_PHONE_LENGTH && phone[0] == '0'
            && phone.find_first_not_of("0123456789") == string::npos;
    }

    void checkMoneyValue(double amount) {
        const double limit = static_cast<double>((numeric_limits<long long>::max)());
        if (!isfinite(amount) || amount <= -limit || amount >= limit)
            throw StaffException("Số tiền phải hữu hạn và nằm trong giới hạn lưu trữ");
    }

    void validate(ShiftType shift) {
        if (shift != ShiftType::Morning && shift != ShiftType::Afternoon && shift != ShiftType::Evening)
            throw StaffException("Ca làm việc không hợp lệ");
    }

    void validate(StoreArea area) {
        if (area != StoreArea::Comics && area != StoreArea::Boardgames && area != StoreArea::General)
            throw StaffException("Khu vực làm việc không hợp lệ");
    }
}

string toString(ShiftType shift) {
    switch (shift) {
    case ShiftType::Morning:   return "Ca sáng (7h-12h)";
    case ShiftType::Afternoon: return "Ca chiều (12h-17h)";
    case ShiftType::Evening:   return "Ca tối (17h-22h)";
    }
    return "Không xác định";
}

string toString(StoreArea area) {
    switch (area) {
    case StoreArea::Comics:     return "Truyện tranh";
    case StoreArea::Boardgames: return "Boardgame";
    case StoreArea::General:    return "Tổng hợp";
    }
    return "Không xác định";
}

// --- [Staff-Tach-Lop\Staff.cpp] ---
Staff::Staff(const string& name, const string& phone, const StaffDate& date, double salary)
    : hireDate_(date), baseSalary_(0) {
    setName(name);
    setPhone(phone);
    setBaseSalary(salary);
    if (StaffDate::today() < date) throw StaffException("Ngày vào làm không được ở tương lai");
}

const string& Staff::getId() const { return staffId_; }
const string& Staff::getName() const { return name_; }
const string& Staff::getPhone() const { return phone_; }
const StaffDate& Staff::getHireDate() const { return hireDate_; }
double Staff::getBaseSalary() const { return baseSalary_; }

void Staff::setName(const string& name) {
    const string value = trimmed(name);
    if (value.empty() || value.size() > STAFF_MAX_NAME_BYTES)
        throw StaffException("Họ tên không được trống và không quá 100 byte UTF-8");
    name_ = value;
}

void Staff::setPhone(const string& phone) {
    if (!validPhone(phone))
        throw StaffException("Số điện thoại phải gồm đúng 10 chữ số và bắt đầu bằng 0");
    phone_ = phone;
}

void Staff::setBaseSalary(double salary) {
    // [OOP] Đóng gói: chỉ cập nhật biến private khi mức lương hợp lệ.
    checkMoneyValue(salary);
    if (salary < 0) throw StaffException("Lương cơ bản không được âm");
    baseSalary_ = salary;
}

void Staff::assignId(const string& prefix) {
    static map<string, int> staffCounters;
    if (!staffId_.empty()) throw StaffException("Nhân viên đã được cấp mã");
    int& counter = staffCounters[prefix];
    if (counter == (numeric_limits<int>::max)()) throw StaffException("Đã hết số thứ tự nhân viên");
    ostringstream id;
    id << prefix << '-' << setfill('0') << setw(4) << counter + 1;
    staffId_ = id.str();
    ++counter;
}

string Staff::formatMoney(double amount) {
    checkMoneyValue(amount);
    const double rounded = round(amount);
    checkMoneyValue(rounded);
    const long long value = static_cast<long long>(rounded);
    string digits = to_string(value < 0 ? -value : value);
    for (size_t i = digits.size(); i > 3; i -= 3) digits.insert(i - 3, ".");
    return (value < 0 ? "-" : "") + digits + " VND";
}

void Staff::display(ostream& os) const {
    // [OOP] Trừu tượng: Staff chỉ cần gọi getRole(), từng lớp con quyết định tên chức vụ.
    os << "Mã nhân viên : " << staffId_ << '\n'
       << "Họ tên       : " << name_ << '\n'
       << "Chức vụ      : " << getRole() << '\n'
       << "Điện thoại   : " << phone_ << '\n'
       << "Ngày vào làm : " << hireDate_.format() << '\n'
       << "Lương cơ bản : " << formatMoney(baseSalary_) << '\n';
}

ostream& operator<<(ostream& os, const Staff& staff) {
    // [OOP] Đa hình: qua tham chiếu Staff, C++ gọi display() của đúng loại nhân viên thực tế.
    staff.display(os);
    return os;
}

// --- [Staff-Tach-Lop\Cashier.cpp] ---
Cashier::Cashier(const string& name, const string& phone, const StaffDate& date,
                 double salary, int counter, ShiftType shift)
    : Staff(name, phone, date, salary), counter_(counter), shift_(shift) {
    if (counter < 1 || counter > CASHIER_MAX_COUNTER)
        throw StaffException("Số quầy phải từ 1 đến 10");
    validate(shift);
    assignId("CA");
}

string Cashier::getRole() const { return "Thu ngân (Cashier)"; }

void Cashier::display(ostream& os) const {
    os << "=============== THU NGÂN (CASHIER) ===============\n";
    // [OOP] Kế thừa: dùng lại hàm của lớp cha trước khi in số quầy và ca làm riêng.
    Staff::display(os);
    os << "Quầy số      : " << counter_ << '\n'
       << "Ca làm việc  : " << toString(shift_) << '\n'
       << "==================================================\n";
}

// --- [Staff-Tach-Lop\InventoryClerk.cpp] ---
InventoryClerk::InventoryClerk(const string& name, const string& phone, const StaffDate& date,
                               double salary, StoreArea area)
    : Staff(name, phone, date, salary), area_(area) {
    validate(area);
    assignId("IC");
}

string InventoryClerk::getRole() const { return "Nhân viên kho (InventoryClerk)"; }

void InventoryClerk::display(ostream& os) const {
    os << "========== NHÂN VIÊN KHO (INVENTORY CLERK) ==========\n";
    Staff::display(os);
    os << "Khu vực      : " << toString(area_) << '\n'
       << "====================================================\n";
}

// --- [Staff-Tach-Lop\SalesAssistant.cpp] ---
SalesAssistant::SalesAssistant(const string& name, const string& phone, const StaffDate& date,
                               double salary, StoreArea area, double target)
    : Staff(name, phone, date, salary), area_(area), target_(target) {
    validate(area);
    if (!isfinite(target) || target < SALES_MIN_TARGET)
        throw StaffException("Chỉ tiêu doanh số tối thiểu là 1000000 VND");
    checkMoneyValue(target);
    assignId("SA");
}

string SalesAssistant::getRole() const { return "Nhân viên bán hàng (SalesAssistant)"; }

void SalesAssistant::display(ostream& os) const {
    os << "======== NHÂN VIÊN BÁN HÀNG (SALES ASSISTANT) ========\n";
    Staff::display(os);
    os << "Khu vực           : " << toString(area_) << '\n'
       << "Chỉ tiêu doanh số : " << formatMoney(target_) << '\n'
       << "=====================================================\n";
}

// --- [Staff-Tach-Lop\StoreManager.cpp] ---
StoreManager::StoreManager(const string& name, const string& phone, const StaffDate& date,
                           double salary) : Staff(name, phone, date, salary) {
    assignId("SM");
}

string StoreManager::getRole() const { return "Quản lý cửa hàng (StoreManager)"; }

void StoreManager::display(ostream& os) const {
    os << "========== QUẢN LÝ CỬA HÀNG (STORE MANAGER) ==========\n";
    Staff::display(os);
    os << "=====================================================\n";
}

// --- [Staff-Tach-Lop\StaffRoster.cpp] ---
namespace {
    string lowerAscii(string text) {
        for (char& c : text) {
            if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
        }
        return text;
    }
}

size_t StaffRoster::size() const { return staff_.size(); }

Staff* StaffRoster::findById(const string& id) const {
    for (const auto& staff : staff_) {
        if (staff->getId() == id) return staff.get();
    }
    return nullptr;
}

vector<Staff*> StaffRoster::findByName(const string& keyword) const {
    return search(keyword, false);
}

vector<Staff*> StaffRoster::findByRole(const string& keyword) const {
    return search(keyword, true);
}

vector<Staff*> StaffRoster::search(const string& keyword, bool byRole) const {
    const string key = lowerAscii(keyword);
    vector<Staff*> result;
    for (const auto& staff : staff_) {
        const string text = byRole ? staff->getRole() : staff->getName();
        if (lowerAscii(text).find(key) != string::npos) result.push_back(staff.get());
    }
    return result;
}

bool StaffRoster::remove(const string& id) {
    for (auto it = staff_.begin(); it != staff_.end(); ++it) {
        if ((*it)->getId() == id) {
            staff_.erase(it);
            return true;
        }
    }
    return false;
}

void StaffRoster::displayAll(ostream& os) const {
    if (staff_.empty()) os << "(Danh sách nhân viên trống)\n";
    // [OOP] Đa hình: toán tử << gọi display() theo loại nhân viên thực tế.
    for (const auto& staff : staff_) os << *staff << '\n';
}

// ============================================================================
// PHẦN 3: PHÂN HỆ KHÁCH HÀNG (code Khách Hàng)
// ============================================================================

// --- [code Khách Hàng\Date.h] ---
// LỚP NGÀY THÁNG (Date) - Quản lý ngày/tháng/năm cho ngày sinh và hạn thẻ
class Date {
private:
    int day, month, year; // Ngày, tháng, năm

    static bool isLeap(int y);            // Kiểm tra năm nhuận
    static int daysInMonth(int m, int y); // Số ngày tối đa trong tháng

public:
    static bool isValid(int d, int m, int y); // Kiểm tra ngày hợp lệ
    Date(int d = 1, int m = 1, int y = 2026); // Khởi tạo ngày hợp lệ

    int getMonth() const; // Lấy tháng (chỉ đọc, dùng để xét ưu đãi tháng sinh nhật)

    bool isOnOrAfter(const Date& o) const; // Kiểm tra ngày này >= ngày o
    string toString() const;               // Chuyển thành chuỗi "dd/mm/yyyy"
    void display() const;                  // In ngày tháng ra màn hình
};

// --- [code Khách Hàng\IRenewable.h] ---
// INTERFACE: IRenewable - Dành cho KH có thẻ / gói ưu đãi cần gia hạn (HSSV, VIP)
class IRenewable {
public:
    virtual ~IRenewable() {}
    virtual bool isExpired(const Date& today) const = 0; // Đã hết hạn chưa
    virtual bool renewExpiry(const Date& newExpiry) = 0; // Gia hạn mới
    virtual Date getExpiryDate() const = 0;              // Lấy ngày hết hạn
};

// --- [code Khách Hàng\Customer.h] ---
// LỚP GỐC TRỪU TƯỢNG: Customer - Chứa thông tin và hành vi chung của mọi KH
class Customer {
private:
    string customerId;         // Mã khách hàng (VD: KH01, DT01)
    int currentBorrowed;       // Số món đồ đang mượn hiện tại
    static int totalCustomers; // Đếm tổng số khách hàng đang tồn tại

protected:
    string phone, email, address; // Số điện thoại, email, địa chỉ

public:
    Customer(const string& id, const string& p, const string& mail,
             const string& addr, int borrowed = 0);
    virtual ~Customer(); // Hàm hủy ảo giải phóng đúng lớp con

    static int getTotalCustomers(); // Lấy tổng số khách hàng hiện có

    // Các hàm getter
    string getCustomerId() const;
    int getCurrentBorrowedCount() const;

    // Các hàm setter cập nhật thông tin liên hệ
    void setPhone(const string& p);
    void setEmail(const string& m);
    void setAddress(const string& a);

    // Các phương thức thuần ảo (bắt buộc lớp con cài đặt)
    virtual string getName() const = 0;                            // Tên KH
    virtual double calculateDiscount(const Date& today) const = 0; // Giảm giá
    virtual int getRentalLimit(const Date& today) const = 0;       // Hạn mức

    // Phương thức ảo có hành vi mặc định
    virtual double getFinalDiscount(const Date& today) const; // % giảm giá thực tế hôm nay

    // Nghiệp vụ thuê / trả đồ
    bool canRent(int qty, const Date& today) const;
    bool borrowItems(int qty, const Date& today);
    bool returnItems(int qty);

    virtual void display() const; // In thông tin chung của khách hàng
};

// --- [code Khách Hàng\IndividualCustomer.h] ---
// NHÁNH 1: KHÁCH CÁ NHÂN (IndividualCustomer) - Kế thừa Customer
class IndividualCustomer : public Customer {
private:
    Date dob;      // Ngày sinh
    string gender; // Giới tính

protected:
    string fullName; // Họ và tên

public:
    IndividualCustomer(const string& id, const string& p, const string& mail,
                       const string& name, const Date& d, const string& gen,
                       const string& addr, int borrowed = 0);

    string getName() const override;

    virtual double getBirthdayDiscount(const Date& today) const; // Mức giảm tháng sinh nhật
    double getFinalDiscount(const Date& today) const override;
    void display() const override;
};

// --- [code Khách Hàng\RegularCustomer.h] ---
// 1.1 Khách thường (RegularCustomer): Hạn mức 3 món | Mặc định 0% | Tháng SN 25%
class RegularCustomer : public IndividualCustomer {
public:
    RegularCustomer(const string& id, const string& p, const string& mail,
                    const string& name, const Date& d, const string& gen,
                    const string& addr, int borrowed = 0);

    int getRentalLimit(const Date& today) const override;
    double calculateDiscount(const Date& today) const override;
    void display() const override;
};

// --- [code Khách Hàng\StudentCustomer.h] ---
// 1.2 Khách HSSV (StudentCustomer) - Đa kế thừa IndividualCustomer + IRenewable
//     Thẻ còn hạn: 5 món, giảm 15% (SN 30%) | Thẻ hết hạn: 3 món, giảm 0% (SN 25%)
class StudentCustomer : public IndividualCustomer, public IRenewable {
private:
    string studentID, schoolName; // MSSV và tên trường
    Date cardExpiry;              // Ngày hết hạn thẻ HSSV

public:
    StudentCustomer(const string& id, const string& p, const string& mail,
                    const string& name, const Date& d, const string& gen,
                    const string& addr, const string& sId, const string& school,
                    const Date& expiry, int borrowed = 0);

    // Thực thi interface IRenewable
    Date getExpiryDate() const override;
    bool isExpired(const Date& today) const override;
    bool renewExpiry(const Date& newExpiry) override;

    int getRentalLimit(const Date& today) const override;
    double calculateDiscount(const Date& today) const override;
    double getBirthdayDiscount(const Date& today) const override;
    void display() const override;
};

// --- [code Khách Hàng\VIPCustomer.h] ---
// 1.3 Khách VIP (VIPCustomer) - Đa kế thừa IndividualCustomer + IRenewable
//     VIP còn hạn: 10 món, giảm 25% (SN 35%) | VIP hết hạn: 3 món, giảm 0% (SN 25%)
class VIPCustomer : public IndividualCustomer, public IRenewable {
private:
    Date vipExpiry;   // Ngày hết hạn gói VIP
    double annualFee; // Phí duy trì VIP hằng năm

public:
    VIPCustomer(const string& id, const string& p, const string& mail,
                const string& name, const Date& d, const string& gen,
                const string& addr, const Date& expiry, double fee = 120000.0, int borrowed = 0);

    // Thực thi interface IRenewable
    Date getExpiryDate() const override;
    bool isExpired(const Date& today) const override;
    bool renewExpiry(const Date& newExpiry) override;

    int getRentalLimit(const Date& today) const override;
    double calculateDiscount(const Date& today) const override;
    double getBirthdayDiscount(const Date& today) const override;
    void display() const override;
};

// --- [code Khách Hàng\PartnerCustomer.h] ---
// NHÁNH 2: ĐỐI TÁC / TỔ CHỨC (PartnerCustomer) - Kế thừa Customer
class PartnerCustomer : public Customer {
protected:
    string orgName; // Tên tổ chức / quán cafe / CLB / đơn vị sự kiện

public:
    PartnerCustomer(const string& id, const string& p, const string& mail,
                    const string& org, const string& addr, int borrowed = 0);

    string getName() const override;
    void display() const override;
};

// --- [code Khách Hàng\CafePartnerCustomer.h] ---
// 2.1 Đối tác Quán Cafe (CafePartnerCustomer):
//     Hạn mức 80 món | Hợp đồng < 6 tháng: 25% | >= 6 tháng: 35%
class CafePartnerCustomer : public PartnerCustomer {
private:
    int contractMonths; // Số tháng ký hợp đồng

public:
    CafePartnerCustomer(const string& id, const string& p, const string& mail,
                        const string& org, const string& addr, int months, int borrowed = 0);

    int getRentalLimit(const Date& today) const override;
    double calculateDiscount(const Date& today) const override;
    void display() const override;
};

// --- [code Khách Hàng\ClubCustomer.h] ---
// 2.2 Câu lạc bộ (ClubCustomer):
//     Hạn mức 20 món | <= 40 thành viên: 15% | > 40 thành viên: 20%
class ClubCustomer : public PartnerCustomer {
private:
    string clubType; // Loại hình CLB (Trường học, Cộng đồng, ...)
    int memberCount; // Số lượng thành viên

public:
    ClubCustomer(const string& id, const string& p, const string& mail,
                 const string& org, const string& addr, const string& type,
                 int members, int borrowed = 0);

    int getRentalLimit(const Date& today) const override;
    double calculateDiscount(const Date& today) const override;
    void display() const override;
};

// --- [code Khách Hàng\EventPartnerCustomer.h] ---
// 2.3 Đối tác Sự kiện (EventPartnerCustomer):
//     Hạn mức 40 món | < 3 ngày: 15% | >= 3 ngày: 25%
class EventPartnerCustomer : public PartnerCustomer {
private:
    string eventName; // Tên sự kiện / chương trình
    int eventDays;    // Số ngày diễn ra sự kiện

public:
    EventPartnerCustomer(const string& id, const string& p, const string& mail,
                         const string& org, const string& addr, const string& eName,
                         int days, int borrowed = 0);

    int getRentalLimit(const Date& today) const override;
    double calculateDiscount(const Date& today) const override;
    void display() const override;
};

// --- [code Khách Hàng\Date.cpp] ---
// isLeap: Kiểm tra năm nhuận
bool Date::isLeap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

// daysInMonth: Trả về số ngày tối đa của tháng m trong năm y
int Date::daysInMonth(int m, int y) {
    if (m == 4 || m == 6 || m == 9 || m == 11) return 30;
    if (m == 2) {
        if (isLeap(y)) return 29;
        else return 28;
    }
    return 31;
}

// isValid: Kiểm tra ngày/tháng/năm có tồn tại hợp lệ không
bool Date::isValid(int d, int m, int y) {
    return y > 0 && m >= 1 && m <= 12 && d >= 1 && d <= daysInMonth(m, y);
}

// Date (Constructor): Khởi tạo ngày tháng và kiểm tra tính hợp lệ
Date::Date(int d, int m, int y) {
    if (y > 0) year = y;
    else year = 2026;

    if (m >= 1 && m <= 12) month = m;
    else month = 1;

    if (d >= 1 && d <= daysInMonth(month, year)) day = d;
    else day = 1;
}

int Date::getMonth() const { return month; }

// isOnOrAfter: Kiểm tra ngày này có lớn hơn hoặc bằng ngày o không
bool Date::isOnOrAfter(const Date& o) const {
    if (year != o.year) return year > o.year;
    if (month != o.month) return month > o.month;
    return day >= o.day;
}

// toString: Chuyển ngày thành chuỗi "dd/mm/yyyy"
string Date::toString() const {
    string dStr = to_string(day);
    if (day < 10) dStr = "0" + dStr;
    string mStr = to_string(month);
    if (month < 10) mStr = "0" + mStr;
    return dStr + "/" + mStr + "/" + to_string(year);
}

// display: In ngày tháng ra màn hình
void Date::display() const {
    cout << toString();
}

// --- [code Khách Hàng\Customer.cpp] ---
// Khởi tạo giá trị ban đầu cho biến tĩnh totalCustomers
int Customer::totalCustomers = 0;

// Customer (Constructor): Khởi tạo thông tin cơ bản và tăng biến đếm tổng KH
Customer::Customer(const string& id, const string& p, const string& mail,
                   const string& addr, int borrowed) {
    customerId = id;
    phone = p;
    email = mail;
    address = addr;
    if (borrowed >= 0) currentBorrowed = borrowed;
    else currentBorrowed = 0;
    totalCustomers++;
}

// ~Customer: Hàm hủy ảo giảm biến đếm tổng KH
Customer::~Customer() {
    totalCustomers--;
}

int Customer::getTotalCustomers() { return totalCustomers; }
string Customer::getCustomerId() const { return customerId; }
int Customer::getCurrentBorrowedCount() const { return currentBorrowed; }

void Customer::setPhone(const string& p) { if (!p.empty()) phone = p; }
void Customer::setEmail(const string& m) { if (!m.empty()) email = m; }
void Customer::setAddress(const string& a) { if (!a.empty()) address = a; }

// getFinalDiscount: Tính % giảm giá thực tế hôm nay
double Customer::getFinalDiscount(const Date& today) const {
    return calculateDiscount(today);
}

// canRent: Kiểm tra khách có đủ hạn mức để mượn thêm qty món không
bool Customer::canRent(int qty, const Date& today) const {
    return qty > 0 && currentBorrowed + qty <= getRentalLimit(today);
}

// borrowItems: Cộng thêm số món đang mượn nếu hợp lệ
bool Customer::borrowItems(int qty, const Date& today) {
    if (!canRent(qty, today)) return false;
    currentBorrowed += qty;
    return true;
}

// returnItems: Trừ bớt số món đang mượn khi khách trả đồ
bool Customer::returnItems(int qty) {
    if (qty <= 0 || qty > currentBorrowed) return false;
    currentBorrowed -= qty;
    return true;
}

// display: In thông tin chung của khách hàng
void Customer::display() const {
    cout << "------------------------------------------\n";
    cout << "Mã KH: " << customerId << " | SĐT: " << phone << "\n";
    cout << "Email: " << email << " | Địa chỉ: " << address << "\n";
    cout << "Đang mượn: " << currentBorrowed << " món\n";
}

// --- [code Khách Hàng\IndividualCustomer.cpp] ---
IndividualCustomer::IndividualCustomer(
    const string& id, const string& p, const string& mail,
    const string& name, const Date& d, const string& gen,
    const string& addr, int borrowed)
    : Customer(id, p, mail, addr, borrowed) {
    dob = d;
    gender = gen;
    fullName = name;
}

string IndividualCustomer::getName() const { return fullName; }

// getBirthdayDiscount: Mức giảm tháng sinh nhật mặc định 25%
double IndividualCustomer::getBirthdayDiscount(const Date&) const {
    return 0.25;
}

// getFinalDiscount: Trùng tháng sinh nhật lấy mức giảm SN, ngược lại lấy mặc định
double IndividualCustomer::getFinalDiscount(const Date& today) const {
    if (dob.getMonth() == today.getMonth())
        return getBirthdayDiscount(today);
    return calculateDiscount(today);
}

void IndividualCustomer::display() const {
    Customer::display();
    cout << "Họ tên: " << fullName << " | Giới tính: " << gender
         << " | Ngày sinh: ";
    dob.display();
    cout << "\n";
}

// --- [code Khách Hàng\RegularCustomer.cpp] ---
RegularCustomer::RegularCustomer(
    const string& id, const string& p, const string& mail,
    const string& name, const Date& d, const string& gen,
    const string& addr, int borrowed)
    : IndividualCustomer(id, p, mail, name, d, gen, addr, borrowed) {}

int RegularCustomer::getRentalLimit(const Date&) const { return 3; }

double RegularCustomer::calculateDiscount(const Date&) const {
    return 0.0;
}

void RegularCustomer::display() const {
    IndividualCustomer::display();
    cout << "Phân khúc: Khách thường\n";
}

// --- [code Khách Hàng\StudentCustomer.cpp] ---
StudentCustomer::StudentCustomer(
    const string& id, const string& p, const string& mail,
    const string& name, const Date& d, const string& gen,
    const string& addr, const string& sId, const string& school,
    const Date& expiry, int borrowed)
    : IndividualCustomer(id, p, mail, name, d, gen, addr, borrowed) {
    studentID = sId;
    schoolName = school;
    cardExpiry = expiry;
}

// getExpiryDate: Lấy ngày hết hạn thẻ HSSV (từ IRenewable)
Date StudentCustomer::getExpiryDate() const { return cardExpiry; }

// isExpired: Kiểm tra thẻ HSSV đã hết hạn so với ngày today chưa
bool StudentCustomer::isExpired(const Date& today) const {
    return !cardExpiry.isOnOrAfter(today);
}

// renewExpiry: Gia hạn thẻ HSSV (hạn mới phải sau hạn cũ)
bool StudentCustomer::renewExpiry(const Date& newExpiry) {
    if (cardExpiry.isOnOrAfter(newExpiry)) return false;
    cardExpiry = newExpiry;
    return true;
}

// getRentalLimit: Thẻ còn hạn mượn 5 món, hết hạn về 3 món
int StudentCustomer::getRentalLimit(const Date& today) const {
    if (!isExpired(today)) return 5;
    else return 3;
}

// calculateDiscount: Thẻ còn hạn giảm 15%, hết hạn 0%
double StudentCustomer::calculateDiscount(const Date& today) const {
    if (!isExpired(today)) return 0.15;
    else return 0.0;
}

// getBirthdayDiscount: Tháng sinh nhật giảm 30% (còn hạn) hoặc 25% (hết hạn)
double StudentCustomer::getBirthdayDiscount(const Date& today) const {
    if (!isExpired(today)) return 0.30;
    else return 0.25;
}

void StudentCustomer::display() const {
    IndividualCustomer::display();
    cout << "Phân khúc: HSSV | MSSV: " << studentID
         << " | Trường: " << schoolName << " | Hạn thẻ: ";
    cardExpiry.display();
    cout << "\n";
}

// --- [code Khách Hàng\VIPCustomer.cpp] ---
VIPCustomer::VIPCustomer(
    const string& id, const string& p, const string& mail,
    const string& name, const Date& d, const string& gen,
    const string& addr, const Date& expiry, double fee, int borrowed)
    : IndividualCustomer(id, p, mail, name, d, gen, addr, borrowed) {
    vipExpiry = expiry;
    if (fee >= 0) annualFee = fee;
    else annualFee = 120000.0;
}

// getExpiryDate: Lấy ngày hết hạn gói VIP (từ IRenewable)
Date VIPCustomer::getExpiryDate() const { return vipExpiry; }

// isExpired: Kiểm tra gói VIP đã hết hạn so với ngày today chưa
bool VIPCustomer::isExpired(const Date& today) const {
    return !vipExpiry.isOnOrAfter(today);
}

// renewExpiry: Gia hạn gói VIP (hạn mới phải sau hạn cũ)
bool VIPCustomer::renewExpiry(const Date& newExpiry) {
    if (vipExpiry.isOnOrAfter(newExpiry)) return false;
    vipExpiry = newExpiry;
    return true;
}

// getRentalLimit: VIP còn hạn mượn 10 món, hết hạn về 3 món
int VIPCustomer::getRentalLimit(const Date& today) const {
    if (!isExpired(today)) return 10;
    else return 3;
}

// calculateDiscount: VIP còn hạn giảm 25%, hết hạn 0%
double VIPCustomer::calculateDiscount(const Date& today) const {
    if (!isExpired(today)) return 0.25;
    else return 0.0;
}

// getBirthdayDiscount: Tháng sinh nhật giảm 35% (còn hạn) hoặc 25% (hết hạn)
double VIPCustomer::getBirthdayDiscount(const Date& today) const {
    if (!isExpired(today)) return 0.35;
    else return 0.25;
}

void VIPCustomer::display() const {
    IndividualCustomer::display();
    cout << "Phân khúc: VIP | Phí: " << (long long)annualFee
         << " VNĐ | Hạn VIP: ";
    vipExpiry.display();
    cout << "\n";
}

// --- [code Khách Hàng\PartnerCustomer.cpp] ---
PartnerCustomer::PartnerCustomer(
    const string& id, const string& p, const string& mail,
    const string& org, const string& addr, int borrowed)
    : Customer(id, p, mail, addr, borrowed) {
    orgName = org;
}

string PartnerCustomer::getName() const { return orgName; }

void PartnerCustomer::display() const {
    Customer::display();
    cout << "Tổ chức: " << orgName << "\n";
}

// --- [code Khách Hàng\CafePartnerCustomer.cpp] ---
CafePartnerCustomer::CafePartnerCustomer(
    const string& id, const string& p, const string& mail,
    const string& org, const string& addr, int months, int borrowed)
    : PartnerCustomer(id, p, mail, org, addr, borrowed) {
    if (months > 0) contractMonths = months;
    else contractMonths = 1;
}

int CafePartnerCustomer::getRentalLimit(const Date&) const {
    return 80;
}

// calculateDiscount: Hợp đồng từ 6 tháng giảm 35%, dưới 6 tháng giảm 25%
double CafePartnerCustomer::calculateDiscount(const Date&) const {
    if (contractMonths >= 6) return 0.35;
    else return 0.25;
}

void CafePartnerCustomer::display() const {
    PartnerCustomer::display();
    cout << "Phân khúc: Quán Cafe | Hợp đồng: "
         << contractMonths << " tháng\n";
}

// --- [code Khách Hàng\ClubCustomer.cpp] ---
ClubCustomer::ClubCustomer(
    const string& id, const string& p, const string& mail,
    const string& org, const string& addr, const string& type,
    int members, int borrowed)
    : PartnerCustomer(id, p, mail, org, addr, borrowed) {
    clubType = type;
    if (members > 0) memberCount = members;
    else memberCount = 1;
}

int ClubCustomer::getRentalLimit(const Date&) const { return 20; }

// calculateDiscount: Trên 40 thành viên giảm 20%, ngược lại giảm 15%
double ClubCustomer::calculateDiscount(const Date&) const {
    if (memberCount > 40) return 0.20;
    else return 0.15;
}

void ClubCustomer::display() const {
    PartnerCustomer::display();
    cout << "Phân khúc: Câu lạc bộ | Loại: " << clubType
         << " | Thành viên: " << memberCount << "\n";
}

// --- [code Khách Hàng\EventPartnerCustomer.cpp] ---
EventPartnerCustomer::EventPartnerCustomer(
    const string& id, const string& p, const string& mail,
    const string& org, const string& addr, const string& eName,
    int days, int borrowed)
    : PartnerCustomer(id, p, mail, org, addr, borrowed) {
    eventName = eName;
    if (days > 0) eventDays = days;
    else eventDays = 1;
}

int EventPartnerCustomer::getRentalLimit(const Date&) const {
    return 40;
}

// calculateDiscount: Sự kiện từ 3 ngày giảm 25%, dưới 3 ngày giảm 15%
double EventPartnerCustomer::calculateDiscount(const Date&) const {
    if (eventDays >= 3) return 0.25;
    else return 0.15;
}

void EventPartnerCustomer::display() const {
    PartnerCustomer::display();
    cout << "Phân khúc: Sự kiện | Tên SK: " << eventName
         << " | Thời lượng: " << eventDays << " ngày\n";
}

// ============================================================================
// PHẦN 4: PHÂN HỆ ĐÁNH GIÁ & PHẢN HỒI (feedback)
// ============================================================================

// --- [feedback\FeedbackException.h] ---
// ============================================================================
// FeedbackException.h — [Lesson 6 - Slide 10]: Lớp ngoại lệ tự định nghĩa
// Kế thừa từ lớp chuẩn `std::exception` của C++ và viết lại (override) hàm `what()`
// giúp phân biệt rõ từng loại lỗi nghiệp vụ khi kiểm tra dữ liệu đánh giá.
// ============================================================================


// ============================================================================
// Lớp ngoại lệ cha dùng chung cho toàn bộ module Feedback (kế thừa std::exception)
// ============================================================================
class FeedbackException : public std::exception {
private:
    std::string message_;  // Biến private lưu câu thông báo lỗi chi tiết

public:
    // Constructor: nhận câu thông báo lỗi và lưu vào biến message_
    FeedbackException(const std::string& message) : message_(message) {}

    // Destructor ảo: bắt buộc có `noexcept` (không ném lỗi khi hủy) để khớp std::exception
    virtual ~FeedbackException() noexcept {}

    // Ghi đè (override) hàm what() của std::exception -> trả về chuỗi C (const char*)
    // để lệnh `cout << e.what();` bên trong khối `catch` in ra đúng lý do lỗi
    const char* what() const noexcept override {
        return message_.c_str();  // Đổi std::string sang kiểu const char*
    }
};

// ============================================================================
// Ngoại lệ con 1: Báo lỗi dữ liệu bắt buộc bị bỏ trống (ID rỗng, tên rỗng...)
// ============================================================================
class InvalidFeedbackDataException : public FeedbackException {
public:
    // Gọi constructor lớp cha FeedbackException và tự gắn nhãn "[Du lieu khong hop le] " ở đầu
    InvalidFeedbackDataException(const std::string& message)
        : FeedbackException("[Du lieu khong hop le] " + message) {}
};

// ============================================================================
// Ngoại lệ con 2: Báo lỗi số sao ngoài [1..5] hoặc số ngày/số phút bị âm
// ============================================================================
class InvalidRatingException : public FeedbackException {
public:
    // Gọi constructor lớp cha và gắn nhãn "[Gia tri ngoai mien cho phep] " ở đầu
    InvalidRatingException(const std::string& message)
        : FeedbackException("[Gia tri ngoai mien cho phep] " + message) {}
};

// ============================================================================
// Ngoại lệ con 3: Báo lỗi khi thêm 1 đánh giá có mã ID đã tồn tại trong danh sách
// ============================================================================
class DuplicateFeedbackException : public FeedbackException {
public:
    // Nhận mã ID bị trùng và ghép sẵn thành câu thông báo rõ ràng
    DuplicateFeedbackException(const std::string& id)
        : FeedbackException("[Trung ma ID] Ma danh gia '" + id + "' da ton tai trong he thong!") {}
};

// --- [feedback\Feedback.h] ---
// ============================================================================
// Feedback.h — Lớp cơ sở trừu tượng (Tầng 0) của toàn bộ hệ thống Đánh giá
// Áp dụng đầy đủ 4 tính chất OOP theo bài giảng thầy Phạm Xuân Hiển:
//  - [Lesson 3 - Đóng gói]: Thuộc tính để private, đọc/sửa qua getter & setter
//  - [Lesson 4 - Kế thừa]: Làm lớp cha cho 2 nhánh đa tầng (Rental & Service) và 8 lớp con
//  - [Lesson 5 - Đa hình]: Hàm ảo (virtual) + hàm thuần ảo (= 0) + destructor ảo (virtual ~)
//  - [Lesson 6 - Trừu tượng & Ngoại lệ]: Tách .h/.cpp, lớp trừu tượng, ném FeedbackException
// ============================================================================


// Liệt kê 4 trạng thái xử lý của một bài đánh giá (dùng enum class để tránh trùng tên)
enum class FeedbackStatus {
    Pending = 0,    // 0: Mới tạo, đang chờ duyệt
    Approved = 1,   // 1: Đã duyệt hiển thị công khai
    Escalated = 2,  // 2: Phát hiện sự cố nghiêm trọng -> gắn cờ xử lý gấp
    Resolved = 3    // 3: Cửa hàng đã giải quyết xong sự cố
};

// Liệt kê 4 mức độ nghiêm trọng của sự cố (sắp tăng dần từ 0 đến 3 để dễ so sánh >=)
enum class SeverityLevel {
    Normal = 0,     // 0: Bình thường, không có sự cố
    Low = 1,        // 1: Mức thấp, cần lưu ý theo dõi
    High = 2,       // 2: Mức cao, cần xử lý sớm
    Critical = 3    // 3: Nghiêm trọng, phải xử lý ngay lập tức
};

// Khai báo 2 hàm tiện ích đổi enum sang chuỗi chữ (cài đặt trong Feedback.cpp)
std::string statusToString(FeedbackStatus status);
std::string severityToString(SeverityLevel level);

// Struct đóng gói 5 thông tin đầu vào chung của mọi đánh giá -> giúp Constructor gọn hơn
struct FeedbackInfo {
    std::string id;            // Mã đánh giá duy nhất (VD: "FB01")
    std::string reviewerName;  // Tên khách hàng gửi đánh giá
    std::string targetName;    // Tên cuốn truyện / bộ Board Game / chi nhánh / quầy dịch vụ
    int rating;                // Số sao tổng quan ban đầu (từ 1 đến 5)
    std::string comment;       // Nội dung bình luận tự do của khách (có thể để trống)
};

// ============================================================================
// LỚP CƠ SỞ TRỪU TƯỢNG: Feedback (không thể tạo trực tiếp đối tượng `Feedback`)
// ============================================================================
class Feedback {
private:
    // [Lesson 3 - Đóng gói]: Giấu kín 9 dữ liệu cốt lõi trong private để bên ngoài
    // không thể tự ý gán sai (VD: rating = 99 hoặc id = ""). Muốn đọc/sửa phải qua hàm public.
    std::string id_;              // Mã đánh giá
    std::string reviewerName_;    // Tên khách hàng
    std::string targetName_;      // Tên sản phẩm / chi nhánh được đánh giá
    int rating_;                  // Số sao gốc (1..5)
    std::string comment_;         // Nội dung bình luận
    FeedbackStatus status_;       // Trạng thái duyệt/xử lý hiện tại
    int helpfulVotes_;            // Số lượt người khác bấm "Hữu ích"
    std::string storeReply_;      // Câu trả lời phản hồi từ cửa hàng
    std::string resolutionNote_;  // Ghi chú kết quả xử lý khi đóng sự cố

protected:
    // [Lesson 4 - Phạm vi protected]: Chỉ lớp cha Feedback và các lớp con kế thừa được gọi.
    // Dùng `static` vì 3 hàm tiện ích này không cần truy cập biến riêng của đối tượng.
    static void validateRating(int value, const std::string& fieldName); // Sai [1..5] -> ném InvalidRatingException
    static double clampScore(double score);                              // Kẹp điểm luôn nằm gọn trong [1.0, 5.0]
    static std::string escapeField(const std::string& input);            // Bảo vệ dấu '|' và '\n' khi ghi file .txt

    // [Lesson 5 & 6]: 3 hàm thuần ảo nội bộ (Template Method) — lớp cha gọi bên trong display()/serialize(),
    // còn từng lớp con tự viết phần in/lưu riêng của mình mà người ngoài không cần gọi trực tiếp.
    virtual void displayDetails() const = 0;                  // Lớp con tự in tiêu chí chi tiết ra màn hình
    virtual std::string getTag() const = 0;                   // Lớp con tự trả về nhãn lưu file (VD: "BG_RENTAL")
    virtual std::string serializeDetails() const = 0;         // Lớp con tự đóng gói biến riêng thành chuỗi

public:
    // [Lesson 3]: Constructor khởi tạo 5 thông tin chung và kiểm tra dữ liệu hợp lệ
    Feedback(const FeedbackInfo& info);

    // [Lesson 5 - Slide 10]: Destructor ảo — BẮT BUỘC phải có `virtual` để khi `delete`
    // qua con trỏ lớp cha `Feedback*`, C++ gọi đúng destructor của lớp con trước rồi mới hủy cha
    virtual ~Feedback() {}

    // [Lesson 3 - Slide 5]: Các hàm get (có `const` cam kết chỉ đọc, không làm thay đổi đối tượng)
    std::string getId() const { return id_; }                          // Lấy mã đánh giá
    std::string getReviewerName() const { return reviewerName_; }      // Lấy tên khách hàng
    std::string getTargetName() const { return targetName_; }          // Lấy tên sản phẩm/chi nhánh
    int getRating() const { return rating_; }                          // Lấy số sao gốc (1..5)
    std::string getComment() const { return comment_; }                // Lấy nội dung bình luận
    FeedbackStatus getStatus() const { return status_; }               // Lấy trạng thái hiện tại
    int getHelpfulVotes() const { return helpfulVotes_; }              // Lấy số lượt vote hữu ích
    std::string getStoreReply() const { return storeReply_; }          // Lấy phản hồi của cửa hàng
    std::string getResolutionNote() const { return resolutionNote_; }  // Lấy ghi chú giải quyết sự cố

    // Các hàm thay đổi trạng thái có kiểm soát (Setter thông minh)
    void approve();                                         // Chuyển trạng thái Pending -> Approved
    void escalate();                                        // Gắn cờ Escalated nếu chưa Resolved
    void markHelpful();                                     // Tăng lượt vote hữu ích thêm +1
    void setComment(const std::string& newComment);         // Cập nhật nội dung bình luận (Update)
    void replyByStore(const std::string& reply);            // Lưu câu phản hồi của cửa hàng (cấm rỗng)
    bool resolve(const std::string& note);                  // Đóng sự cố kèm ghi chú (trả false nếu đã đóng)
    void restoreState(FeedbackStatus status, int helpfulVotes,
                      const std::string& reply, const std::string& note); // Khôi phục trạng thái khi đọc file

    // [Lesson 5 - Slide 11]: 5 hàm thuần ảo (= 0) biến Feedback thành Lớp cơ sở trừu tượng.
    // Bắt buộc MỌI lớp con cụ thể (cả 8 lớp) phải tự cài đặt (override) công thức riêng:
    virtual std::string getType() const = 0;            // 1. Trả về tên tiếng Anh/loại đánh giá
    virtual double calculateScore() const = 0;          // 2. Tính điểm quy đổi theo trọng số riêng
    virtual SeverityLevel evaluateSeverity() const = 0; // 3. Tự đánh giá mức độ nghiêm trọng sự cố
    virtual std::string generateActionPlan() const = 0; // 4. Đề xuất hướng xử lý cho nhân viên
    virtual int calculateRewardPoints() const = 0;      // 5. Tính điểm thưởng tích lũy đổi Voucher

    // [Lesson 3 Slide 13 + Lesson 5]: Hàm nhân bản đa hình (Prototype Pattern)
    // Giúp FeedbackManager sao chép sâu (deep copy) đúng đối tượng lớp con qua con trỏ Feedback*
    virtual Feedback* clone() const = 0;

    // Hàm public bọc gọi getTag() để FeedbackManager lọc danh sách theo loại đánh giá
    std::string getCategoryTag() const { return getTag(); }

    // Hàm xuất thông tin đầy đủ ra màn hình (cout) và đóng gói chuỗi ghi file
    void display() const;
    std::string serialize() const;
};

// --- [feedback\RentalFeedback.h] ---
// ============================================================================
// RentalFeedback.h — [Lesson 4 - Kế thừa đa tầng]: Lớp trung gian Tầng 1 (Nhánh 1)
// Gom 2 thuộc tính chung của mọi dịch vụ CHO THUÊ (Thuê truyện tranh & Thuê Board Game)
// để tránh lặp lại code ở 2 lớp con. Vẫn là lớp trừu tượng vì chưa cài 5 hàm thuần ảo của cha.
// ============================================================================


class RentalFeedback : public Feedback {
private:
    int rentalDays_;       // Số ngày khách thuê (bắt buộc > 0)
    bool durationEnough_;  // Thời hạn thuê có đủ để đọc hết truyện / chơi xong game không?

public:
    // Constructor: nhận thông tin chung + số ngày thuê + đánh giá thời lượng thuê
    RentalFeedback(const FeedbackInfo& info, int rentalDays, bool durationEnough);

    // [Lesson 3 - Slide 5]: Các hàm get chỉ đọc dữ liệu private an toàn
    int getRentalDays() const { return rentalDays_; }          // Lấy số ngày thuê
    bool isDurationEnough() const { return durationEnough_; }  // Kiểm tra thời hạn thuê có đủ không

    // Các hàm set có kiểm tra ràng buộc (ném InvalidRatingException nếu rentalDays <= 0)
    void setRentalDays(int rentalDays);
    void setDurationEnough(bool durationEnough);
};

// --- [feedback\ComicRentalFeedback.h] ---
// ============================================================================
// ComicRentalFeedback.h — LỚP CON 2: Đánh giá sau khi THUÊ truyện tranh
// Kế thừa đa tầng (Tầng 2): Feedback -> RentalFeedback -> ComicRentalFeedback
// ============================================================================



class ComicRentalFeedback : public RentalFeedback {
private:
    // 3 thuộc tính riêng chỉ có ở nghiệp vụ Thuê truyện tranh (đóng gói trong private)
    int bookCondition_;      // Điểm độ mới, sạch đẹp của cuốn sách thuê (1..5)
    bool reportedDamage_;    // true = khách báo phát hiện sách bị rách/bung gáy/ố bẩn
    std::string damageNote_; // Ghi chú vị trí rách/hỏng (bắt buộc nhập nếu reportedDamage_ == true)

    // 3 hàm nội bộ ghi đè từ lớp cha Feedback
    void displayDetails() const override;
    std::string getTag() const override { return "COMIC_RENTAL"; }
    std::string serializeDetails() const override;

public:
    // Constructor: nhận info + 2 tham số của RentalFeedback + 3 tham số riêng của Thuê truyện
    ComicRentalFeedback(const FeedbackInfo& info, int rentalDays, bool durationEnough,
                        int bookCondition, bool reportedDamage,
                        const std::string& damageNote = "");

    // [Lesson 3 - Slide 5]: Các hàm get đọc thuộc tính private an toàn
    int getBookCondition() const { return bookCondition_; }    // Lấy điểm tình trạng sách
    bool hasReportedDamage() const { return reportedDamage_; } // Kiểm tra có báo hỏng không
    std::string getDamageNote() const { return damageNote_; }  // Lấy mô tả chi tiết vết hỏng

    // [Lesson 5 - Đa hình]: Cài đặt lại 5 hàm thuần ảo + clone()
    std::string getType() const override { return "Comic Rental Feedback"; }
    double calculateScore() const override;
    SeverityLevel evaluateSeverity() const override;
    std::string generateActionPlan() const override;
    int calculateRewardPoints() const override;
    Feedback* clone() const override { return new ComicRentalFeedback(*this); }
};

// --- [feedback\BoardGameRentalFeedback.h] ---
// ============================================================================
// BoardGameRentalFeedback.h — LỚP CON 3: Đánh giá sau khi THUÊ Board Game
// Kế thừa đa tầng (Tầng 2): Feedback -> RentalFeedback -> BoardGameRentalFeedback
// (Lưu ý nghiệp vụ: cửa hàng chỉ CHO THUÊ Board Game, KHÔNG bán mới Board Game)
// ============================================================================



class BoardGameRentalFeedback : public RentalFeedback {
private:
    // 3 thuộc tính riêng chỉ có ở nghiệp vụ Thuê Board Game
    int completeness_;          // Điểm độ đầy đủ quân cờ, xúc xắc, thẻ bài trong hộp (1..5)
    int rulebookClarity_;       // Điểm độ dễ hiểu của sách luật chơi đi kèm (1..5)
    std::string missingPieces_; // Liệt kê linh kiện bị thiếu (để trống "" nếu đủ 100%)

    // 3 hàm nội bộ ghi đè từ lớp cha Feedback
    void displayDetails() const override;
    std::string getTag() const override { return "BG_RENTAL"; }
    std::string serializeDetails() const override;

public:
    // Constructor: nhận info + 2 tham số RentalFeedback + 3 tham số riêng của Thuê Board Game
    BoardGameRentalFeedback(const FeedbackInfo& info, int rentalDays, bool durationEnough,
                            int completeness, int rulebookClarity,
                            const std::string& missingPieces = "");

    // [Lesson 3 - Slide 5]: Các hàm get đọc thuộc tính private an toàn
    int getCompleteness() const { return completeness_; }        // Lấy điểm độ đầy đủ linh kiện
    int getRulebookClarity() const { return rulebookClarity_; }  // Lấy điểm độ dễ hiểu luật chơi
    std::string getMissingPieces() const { return missingPieces_; } // Lấy danh sách linh kiện bị thiếu

    // [Lesson 5 - Đa hình]: Cài đặt lại 5 hàm thuần ảo + clone()
    std::string getType() const override { return "Board Game Rental Feedback"; }
    double calculateScore() const override;
    SeverityLevel evaluateSeverity() const override;
    std::string generateActionPlan() const override;
    int calculateRewardPoints() const override;
    Feedback* clone() const override { return new BoardGameRentalFeedback(*this); }
};

// --- [feedback\ServiceFeedback.h] ---
// ============================================================================
// ServiceFeedback.h — [Lesson 4 - Kế thừa đa tầng]: Lớp trung gian Tầng 1 (Nhánh 2)
// Song song với RentalFeedback, gom 2 thuộc tính chung cho 4 dịch vụ TẠI CỬA HÀNG:
//   - TableSessionFeedback (Chơi Board Game / đọc truyện tại bàn)
//   - MembershipFeedback   (Gói Hội viên / Thẻ thành viên quán)
//   - CafeDrinkFeedback    (Đồ uống & Snack tại quầy Cafe đọc truyện)
//   - SupportFeedback      (Hỗ trợ đổi trả / xử lý khiếu nại tại quầy)
// ============================================================================


class ServiceFeedback : public Feedback {
private:
    int staffAttitude_;    // Điểm thái độ nhân viên / Game Master / Pha chế / CSKH (1..5)
    int waitTimeMinutes_;  // Thời gian khách phải chờ tại quán tính bằng phút (>= 0)

public:
    // Constructor: nhận thông tin chung + điểm nhân viên + số phút chờ
    ServiceFeedback(const FeedbackInfo& info, int staffAttitude, int waitTimeMinutes);

    // [Lesson 3 - Slide 5]: Các hàm get đọc thuộc tính private an toàn
    int getStaffAttitude() const { return staffAttitude_; }      // Lấy điểm thái độ nhân viên
    int getWaitTimeMinutes() const { return waitTimeMinutes_; }  // Lấy thời gian chờ (phút)

    // Các hàm set có kiểm tra ngoại lệ (điểm phải 1..5, phút chờ phải >= 0)
    void setStaffAttitude(int staffAttitude);
    void setWaitTimeMinutes(int waitTimeMinutes);
};

// --- [feedback\TableSessionFeedback.h] ---
// ============================================================================
// TableSessionFeedback.h — LỚP CON 5: Đánh giá chơi tại bàn / Cafe đọc truyện
// Kế thừa đa tầng (Tầng 2): Feedback -> ServiceFeedback -> TableSessionFeedback
// Tái sử dụng sẵn `staffAttitude_` (điểm Game Master) và `waitTimeMinutes_` (phút chờ bàn)!
// ============================================================================



class TableSessionFeedback : public ServiceFeedback {
private:
    // 2 thuộc tính riêng chỉ có ở trải nghiệm Chơi tại bàn
    std::string tableCode_;  // Mã số bàn khách ngồi (VD: "B04", "VIP01")
    int ambienceRating_;     // Điểm không gian quán, ánh sáng, máy lạnh, độ ồn (1..5)

    // 3 hàm nội bộ ghi đè từ lớp cha Feedback
    void displayDetails() const override;
    std::string getTag() const override { return "TABLE_SESSION"; }
    std::string serializeDetails() const override;

public:
    // Constructor: nhận info + mã bàn + điểm Game Master + điểm không gian + phút chờ bàn
    TableSessionFeedback(const FeedbackInfo& info, const std::string& tableCode,
                         int gameMasterRating, int ambienceRating, int waitTimeMinutes);

    // [Lesson 3 - Slide 5]: Các hàm get đọc thuộc tính private an toàn
    std::string getTableCode() const { return tableCode_; }          // Lấy mã số bàn
    int getGameMasterRating() const { return getStaffAttitude(); }   // Lấy điểm Game Master từ lớp cha ServiceFeedback
    int getAmbienceRating() const { return ambienceRating_; }        // Lấy điểm không gian quán

    // [Lesson 5 - Đa hình]: Cài đặt lại 5 hàm thuần ảo + clone()
    std::string getType() const override { return "Table Session Feedback"; }
    double calculateScore() const override;
    SeverityLevel evaluateSeverity() const override;
    std::string generateActionPlan() const override;
    int calculateRewardPoints() const override;
    Feedback* clone() const override { return new TableSessionFeedback(*this); }
};

// --- [feedback\MembershipFeedback.h] ---
// ============================================================================
// MembershipFeedback.h — LỚP CON 6: Đánh giá GÓI HỘI VIÊN / THẺ THÀNH VIÊN quán
// Kế thừa đa tầng (Tầng 2): Feedback -> ServiceFeedback -> MembershipFeedback
// Dùng chung thái độ nhân viên làm thẻ & phút chờ kích hoạt từ lớp cha ServiceFeedback
// ============================================================================



class MembershipFeedback : public ServiceFeedback {
private:
    // 3 thuộc tính riêng của gói Hội viên tại quán
    std::string tierName_;  // Hạng thẻ hội viên (VD: "Thang", "Quy", "VIP")
    int benefitRating_;     // Điểm hài lòng về quyền lợi ưu đãi / miễn tiền cọc (1..5)
    bool wouldRenew_;       // true = khách muốn gia hạn thẻ kỳ sau, false = không gia hạn

    // 3 hàm nội bộ ghi đè từ lớp cha Feedback
    void displayDetails() const override;
    std::string getTag() const override { return "MEMBERSHIP"; }
    std::string serializeDetails() const override;

public:
    // Constructor: nhận info + 2 biến của ServiceFeedback + 3 biến riêng của Hội viên
    MembershipFeedback(const FeedbackInfo& info, int staffAttitude, int waitTimeMinutes,
                       const std::string& tierName, int benefitRating, bool wouldRenew);

    // [Lesson 3 - Slide 5]: Các hàm get đọc thuộc tính private an toàn
    std::string getTierName() const { return tierName_; }    // Lấy tên hạng thẻ
    int getBenefitRating() const { return benefitRating_; }  // Lấy điểm hài lòng quyền lợi
    bool wouldRenew() const { return wouldRenew_; }          // Kiểm tra có muốn gia hạn không

    // [Lesson 5 - Đa hình]: Cài đặt lại 5 hàm thuần ảo + clone()
    std::string getType() const override { return "Membership Feedback (" + tierName_ + ")"; }
    double calculateScore() const override;
    SeverityLevel evaluateSeverity() const override;
    std::string generateActionPlan() const override;
    int calculateRewardPoints() const override;
    Feedback* clone() const override { return new MembershipFeedback(*this); }
};

// --- [feedback\CafeDrinkFeedback.h] ---
// ============================================================================
// CafeDrinkFeedback.h — LỚP CON 7: Đánh giá ĐỒ UỐNG & SNACK tại quầy Cafe quán
// Kế thừa đa tầng (Tầng 2): Feedback -> ServiceFeedback -> CafeDrinkFeedback
// Dùng chung thái độ pha chế/phục vụ & thời gian chờ ra món từ lớp cha ServiceFeedback
// ============================================================================



class CafeDrinkFeedback : public ServiceFeedback {
private:
    // 3 thuộc tính riêng của quầy Cafe & Snack đọc truyện
    std::string menuItem_;  // Tên món nước hoặc đồ ăn nhẹ (VD: "Tra dao cam sa")
    int tasteRating_;       // Điểm đánh giá hương vị, chất lượng món (1..5)
    int priceValueRating_;  // Điểm mức độ hợp lý của giá cả (1..5)

    // 3 hàm nội bộ ghi đè từ lớp cha Feedback
    void displayDetails() const override;
    std::string getTag() const override { return "CAFE_DRINK"; }
    std::string serializeDetails() const override;

public:
    // Constructor: nhận info + 2 biến của ServiceFeedback + 3 biến riêng của quầy Cafe
    CafeDrinkFeedback(const FeedbackInfo& info, int staffAttitude, int waitTimeMinutes,
                      const std::string& menuItem, int tasteRating, int priceValueRating);

    // [Lesson 3 - Slide 5]: Các hàm get đọc thuộc tính private an toàn
    std::string getMenuItem() const { return menuItem_; }         // Lấy tên món nước/snack
    int getTasteRating() const { return tasteRating_; }           // Lấy điểm hương vị
    int getPriceValueRating() const { return priceValueRating_; } // Lấy điểm giá cả hợp lý

    // [Lesson 5 - Đa hình]: Cài đặt lại 5 hàm thuần ảo + clone()
    std::string getType() const override { return "Cafe & Snack Feedback (" + menuItem_ + ")"; }
    double calculateScore() const override;
    SeverityLevel evaluateSeverity() const override;
    std::string generateActionPlan() const override;
    int calculateRewardPoints() const override;
    Feedback* clone() const override { return new CafeDrinkFeedback(*this); }
};

// --- [feedback\SupportFeedback.h] ---
// ============================================================================
// SupportFeedback.h — LỚP CON 8: Đánh giá HỖ TRỢ ĐỔI TRẢ / KHIẾU NẠI TẠI QUẦY
// Kế thừa đa tầng (Tầng 2): Feedback -> ServiceFeedback -> SupportFeedback
// Dùng chung thái độ nhân viên CSKH & thời gian chờ xử lý từ lớp cha ServiceFeedback
// ============================================================================



class SupportFeedback : public ServiceFeedback {
private:
    // 3 thuộc tính riêng của nghiệp vụ Hỗ trợ đổi trả / khiếu nại tại quầy
    std::string issueCategory_;  // Loại hỗ trợ (VD: "Doi truyen loi", "Bu linh kien", "Gia han")
    int fairnessRating_;         // Điểm mức độ giải quyết công bằng, thỏa đáng (1..5)
    bool resolvedAtCounter_;     // true = xử lý xong ngay tại quầy, false = khách phải chờ hẹn lại

    // 3 hàm nội bộ ghi đè từ lớp cha Feedback
    void displayDetails() const override;
    std::string getTag() const override { return "SUPPORT"; }
    std::string serializeDetails() const override;

public:
    // Constructor: nhận info + 2 biến của ServiceFeedback + 3 biến riêng của Hỗ trợ tại quầy
    SupportFeedback(const FeedbackInfo& info, int staffAttitude, int waitTimeMinutes,
                    const std::string& issueCategory, int fairnessRating, bool resolvedAtCounter);

    // [Lesson 3 - Slide 5]: Các hàm get đọc thuộc tính private an toàn
    std::string getIssueCategory() const { return issueCategory_; } // Lấy loại sự cố cần hỗ trợ
    int getFairnessRating() const { return fairnessRating_; }       // Lấy điểm mức độ thỏa đáng
    bool isResolvedAtCounter() const { return resolvedAtCounter_; } // Kiểm tra đã xử lý xong tại quầy chưa

    // [Lesson 5 - Đa hình]: Cài đặt lại 5 hàm thuần ảo + clone()
    std::string getType() const override { return "Counter Support Feedback (" + issueCategory_ + ")"; }
    double calculateScore() const override;
    SeverityLevel evaluateSeverity() const override;
    std::string generateActionPlan() const override;
    int calculateRewardPoints() const override;
    Feedback* clone() const override { return new SupportFeedback(*this); }
};

// --- [feedback\ComicPurchaseFeedback.h] ---
// ============================================================================
// ComicPurchaseFeedback.h — LỚP CON 1: Đánh giá sau khi MUA truyện tranh
// Kế thừa trực tiếp từ lớp cơ sở trừu tượng Feedback (Tầng 1)
// ============================================================================



class ComicPurchaseFeedback : public Feedback {
private:
    // 4 thuộc tính riêng chỉ có ở nghiệp vụ Mua truyện tranh (đóng gói kín trong private)
    int printQuality_;         // Điểm chất lượng giấy, mực in sắc nét (1..5)
    int packaging_;            // Điểm đóng gói chống móp góc truyện (1..5)
    int story_;                // Điểm nội dung cốt truyện hay/dở (1..5)
    bool isCollectorEdition_;  // true = bản sưu tầm giới hạn, false = bản phổ thông

    // 3 hàm nội bộ ghi đè (override) các hàm thuần ảo protected của lớp cha Feedback
    void displayDetails() const override;          // In dòng tiêu chí riêng của Mua truyện
    std::string getTag() const override { return "COMIC_PURCHASE"; } // Nhãn nhận diện khi lưu/đọc file .txt
    std::string serializeDetails() const override;                 // Đóng gói 4 biến riêng thành chuỗi lưu file

public:
    // Constructor: nhận 5 thông tin chung (info) + 4 thông số riêng của Mua truyện
    ComicPurchaseFeedback(const FeedbackInfo& info, int printQuality,
                          int packaging, int story, bool isCollectorEdition);

    // [Lesson 3 - Slide 5]: Các hàm get đọc thuộc tính private an toàn (chỉ đọc, có const)
    int getPrintQuality() const { return printQuality_; }          // Lấy điểm chất lượng in
    int getPackaging() const { return packaging_; }                // Lấy điểm đóng gói
    int getStory() const { return story_; }                        // Lấy điểm nội dung cốt truyện
    bool isCollectorEdition() const { return isCollectorEdition_; } // Kiểm tra có phải bản sưu tầm không

    // [Lesson 5 - Đa hình]: Cài đặt lại (override) 5 hàm thuần ảo public của lớp cha Feedback
    std::string getType() const override;                // Trả về tên loại đánh giá (Bản sưu tầm / Thường)
    double calculateScore() const override;              // Tính điểm quy đổi theo trọng số riêng
    SeverityLevel evaluateSeverity() const override;     // Tự đánh giá mức độ nghiêm trọng sự cố
    std::string generateActionPlan() const override;     // Đề xuất hướng xử lý cho nhân viên
    int calculateRewardPoints() const override;          // Tính điểm thưởng đổi Voucher (20đ sưu tầm / 10đ thường)

    // Nhân bản sâu (deep copy) đúng đối tượng ComicPurchaseFeedback khi sao chép FeedbackManager
    Feedback* clone() const override { return new ComicPurchaseFeedback(*this); }
};

// --- [feedback\BuybackFeedback.h] ---
// ============================================================================
// BuybackFeedback.h — LỚP CON 4: Đánh giá sau khi BÁN LẠI truyện cũ cho cửa hàng
// Kế thừa trực tiếp từ lớp cơ sở trừu tượng Feedback (Tầng 1)
// ============================================================================



class BuybackFeedback : public Feedback {
private:
    // 4 thuộc tính riêng của nghiệp vụ Thu mua truyện cũ (đóng gói kín trong private)
    std::string itemKind_;  // Loại hàng khách bán lại (VD: "Comic Set", "Truyen le")
    int priceFairness_;     // Điểm mức độ hợp lý của giá thu mua (1..5)
    int staffAttitude_;     // Điểm thái độ nhân viên thẩm định/thu mua (1..5)
    bool wouldSellAgain_;   // true = khách hài lòng và muốn bán lại truyện cũ lần sau

    // 3 hàm nội bộ ghi đè từ lớp cha Feedback
    void displayDetails() const override;
    std::string getTag() const override { return "BUYBACK"; }
    std::string serializeDetails() const override;

public:
    // Constructor: nhận info + 4 thông số riêng của nghiệp vụ Thu mua
    BuybackFeedback(const FeedbackInfo& info, const std::string& itemKind,
                    int priceFairness, int staffAttitude, bool wouldSellAgain);

    // [Lesson 3 - Slide 5]: Các hàm get đọc thuộc tính private an toàn
    std::string getItemKind() const { return itemKind_; }      // Lấy loại hàng bán lại
    int getPriceFairness() const { return priceFairness_; }    // Lấy điểm giá thu mua
    int getStaffAttitude() const { return staffAttitude_; }    // Lấy điểm thái độ nhân viên
    bool wouldSellAgain() const { return wouldSellAgain_; }    // Kiểm tra có muốn bán lại lần sau không

    // [Lesson 5 - Đa hình]: Cài đặt lại 5 hàm thuần ảo + clone()
    std::string getType() const override { return "Buyback Feedback (" + itemKind_ + ")"; }
    double calculateScore() const override;
    SeverityLevel evaluateSeverity() const override;
    std::string generateActionPlan() const override;
    int calculateRewardPoints() const override;
    Feedback* clone() const override { return new BuybackFeedback(*this); }
};

// --- [feedback\RewardSystem.h] ---
// ============================================================================
// RewardSystem.h — Lớp hỗ trợ độc lập: Hệ thống Tích điểm & Đổi Voucher
// Tách riêng nhiệm vụ tính thưởng khỏi FeedbackManager (Nguyên lý Đơn nhiệm - SRP)
// và gọi hàm đa hình `fb->calculateRewardPoints()` trên từng đối tượng Feedback*.
// ============================================================================



class RewardSystem {
public:
    // Hàm static (gọi trực tiếp bằng `RewardSystem::...` không cần tạo biến đối tượng):
    // 1. Cộng dồn tổng điểm thưởng của 1 khách hàng theo tên
    static int getCustomerTotalPoints(const std::vector<Feedback*>& list,
                                      const std::string& customerName);

    // 2. Quy đổi tổng số điểm thành hạng Voucher ưu đãi (Đồng / Bạc / VIP)
    static std::string determineVoucherTier(int totalPoints);

    // 3. Gom nhóm theo tên khách hàng, sắp xếp từ điểm cao -> thấp và in bảng đổi Voucher
    static void displayCustomerRewards(const std::vector<Feedback*>& list);
};

// --- [feedback\FeedbackManager.h] ---
// ============================================================================
// FeedbackManager.h — Lớp quản lý danh sách đa hình theo bài giảng Thầy Hiển
// (Lesson 5 Slide 4 & 10: Con trỏ lớp cơ sở Feedback* + cấp phát động new/delete
//  + Lesson 3 Slide 13: Luật Bộ Ba — Copy Constructor, operator=, Destructor)
// ============================================================================



class FeedbackManager {
private:
    // [Lesson 5 - Slide 4 & 10]: Mảng con trỏ lớp cơ sở (Feedback*) lưu chung cả 8 lớp con
    // -> giúp gọi các hàm ảo (calculateScore, evaluateSeverity...) tự chạy đúng lớp con!
    std::vector<Feedback*> list_;

    // Thùng rác lưu tạm các đánh giá vừa xóa để hỗ trợ Hoàn tác xóa (Undo Delete).
    // Mọi con trỏ trong trash_ cũng được sao chép sâu và `delete` sạch trong Rule of Three!
    std::vector<Feedback*> trash_;

public:
    FeedbackManager() {}  // Constructor mặc định: tự tạo 2 vector rỗng

    // [Lesson 3 - Slide 13]: LUẬT BỘ BA (Rule of Three) bắt buộc khi lớp tự quản lý `new`/`delete`:
    // 1. Copy Constructor: sao chép sâu (deep copy) cả list_ và trash_ bằng hàm đa hình clone()
    FeedbackManager(const FeedbackManager& other);
    // 2. Toán tử gán (=): xóa bộ nhớ cũ rồi sao chép sâu từ `other` (tránh lỗi Double Free!)
    FeedbackManager& operator=(const FeedbackManager& other);
    // 3. Destructor: giải phóng toàn bộ bộ nhớ đã cấp phát bằng `new` ở cả list_ và trash_
    ~FeedbackManager();

    // --- NHÓM 1: CRUD & THÙNG RÁC HOÀN TÁC (Undo Delete) ---
    bool addFeedback(Feedback* fb);             // Thêm đánh giá (trùng ID -> tự delete & ném ngoại lệ)
    Feedback* findById(const std::string& id) const; // Tìm đánh giá theo mã ID (không thấy trả nullptr)
    bool removeFeedback(const std::string& id); // Xóa mềm: chuyển đánh giá từ list_ sang thùng rác trash_
    bool undoLastDelete();                      // Khôi phục đánh giá vừa xóa gần nhất từ trash_ về list_
    int emptyTrash();                           // Dọn sạch thùng rác: gọi `delete` giải phóng bộ nhớ thật
    std::size_t getTrashCount() const { return trash_.size(); } // Đếm số đánh giá đang nằm trong thùng rác
    bool resolveFeedback(const std::string& id, const std::string& note); // Đóng sự cố theo mã ID

    // --- NHÓM 2: TÌM KIẾM, LỌC & PHÁT HIỆN BẤT THƯỜNG ---
    void displayByTarget(const std::string& keyword) const; // Tìm gần đúng theo tên sản phẩm / chi nhánh
    void displayByTag(const std::string& tag) const;        // Lọc đúng theo loại (VD: "BG_RENTAL", "MEMBERSHIP")
    void displayLowRated(double maxScore = 2.5) const;      // Lọc các đánh giá điểm thấp <= maxScore
    void displaySuspiciousFeedbacks() const;                // Phát hiện lệch sao bất thường hoặc bình luận spam

    // --- NHÓM 3: THỐNG KÊ, BIỂU ĐỒ SAO & TÍCH ĐIỂM VOUCHER ---
    double calculateAverageScore() const;            // Tính điểm quy đổi trung bình toàn cửa hàng
    void displayAll() const;                         // In toàn bộ danh sách đánh giá
    void displayUrgentIssues() const;                // In các sự cố mức High / Critical chưa đóng
    void displayTargetRanking() const;               // Xếp hạng sản phẩm / chi nhánh từ cao -> thấp
    void displayTopHelpful(std::size_t topN = 3) const; // In Top N đánh giá có nhiều vote hữu ích nhất
    void displayStarDistribution() const;            // Vẽ biểu đồ cột phân bố sao (5 sao -> 1 sao)
    void displaySummaryReport() const;               // In báo cáo tổng quan + biểu đồ phân bố sao
    void displayRewardBoard() const;                 // Gọi RewardSystem in bảng tích điểm & đổi Voucher

    // --- NHÓM 4: LƯU / ĐỌC FILE & XUẤT EXCEL (.CSV) ---
    bool saveToFile(const std::string& filePath) const; // Lưu toàn bộ đánh giá xuống file văn bản (.txt)
    int loadFromFile(const std::string& filePath);      // Đọc lại từ file .txt và tự tạo đúng từng lớp con
    bool exportToCSV(const std::string& filePath) const;// Xuất bảng Excel (.csv chuẩn UTF-8 BOM)

    // --- Tiện ích tích hợp cho hệ thống tổng hợp (chỉ đọc, không đổi hành vi gốc) ---
    std::size_t getTotalCount() const { return list_.size(); }
    int getCustomerPoints(const std::string& customerName) const {
        return RewardSystem::getCustomerTotalPoints(list_, customerName);
    }
    std::string getCustomerVoucherTier(const std::string& customerName) const {
        return RewardSystem::determineVoucherTier(getCustomerPoints(customerName));
    }
};

// --- [feedback\Feedback.cpp] ---
// ============================================================================
// Feedback.cpp — Cài đặt chi tiết từng hàm cho lớp cơ sở trừu tượng Feedback
// ============================================================================



// Hàm đổi enum FeedbackStatus sang chuỗi chữ để in ra màn hình hoặc xuất CSV
string statusToString(FeedbackStatus status) {
    switch (status) {                                       // Kiểm tra từng giá trị của enum
        case FeedbackStatus::Pending:   return "Pending";   // Đang chờ duyệt
        case FeedbackStatus::Approved:  return "Approved";  // Đã duyệt công khai
        case FeedbackStatus::Escalated: return "Escalated"; // Cảnh báo cần xử lý gấp
        case FeedbackStatus::Resolved:  return "Resolved";  // Đã giải quyết xong sự cố
    }
    return "Unknown";  // Giá trị dự phòng nếu rơi ngoài 4 trạng thái trên
}

// Hàm đổi enum SeverityLevel (mức độ nghiêm trọng) sang chuỗi chữ in hoa
string severityToString(SeverityLevel level) {
    switch (level) {
        case SeverityLevel::Normal:   return "NORMAL";   // Bình thường
        case SeverityLevel::Low:      return "LOW";      // Mức thấp
        case SeverityLevel::High:     return "HIGH";     // Mức cao
        case SeverityLevel::Critical: return "CRITICAL"; // Nghiêm trọng nhất
    }
    return "UNKNOWN";
}

// ============================================================================
// CONSTRUCTOR (Phương thức thiết lập — Lesson 3)
// Dùng danh sách khởi tạo sau dấu `:` để gán ngay giá trị vào 9 biến private,
// rồi kiểm tra hợp lệ dữ liệu (sai thì ném ngoại lệ ngay, không tạo đối tượng lỗi).
// ============================================================================
Feedback::Feedback(const FeedbackInfo& info)
    : id_(info.id),                     // Gán mã đánh giá từ struct FeedbackInfo
      reviewerName_(info.reviewerName), // Gán tên khách hàng
      targetName_(info.targetName),     // Gán tên sản phẩm / chi nhánh
      rating_(info.rating),             // Gán số sao gốc (1..5)
      comment_(info.comment),           // Gán bình luận (cho phép rỗng)
      status_(FeedbackStatus::Pending), // Mới tạo luôn ở trạng thái Pending (chờ duyệt)
      helpfulVotes_(0),                 // Ban đầu có 0 lượt bấm hữu ích
      storeReply_(),                    // Ban đầu cửa hàng chưa trả lời (chuỗi rỗng)
      resolutionNote_() {               // Ban đầu chưa có ghi chú đóng sự cố
    if (id_.empty()) {                  // Cấm mã ID bỏ trống
        throw InvalidFeedbackDataException("Ma danh gia (ID) khong duoc de trong!");
    }
    if (reviewerName_.empty()) {        // Cấm tên khách hàng bỏ trống
        throw InvalidFeedbackDataException("Ten khach hang khong duoc de trong!");
    }
    if (targetName_.empty()) {          // Cấm tên sản phẩm/chi nhánh bỏ trống
        throw InvalidFeedbackDataException("Ten san pham / chi nhanh khong duoc de trong!");
    }
    // Kiểm tra số sao tổng quan phải nằm trong [1, 5]
    validateRating(rating_, "Diem danh gia tong quan");
}

// Hàm protected kiểm tra mọi điểm đánh giá phải nằm trong [1..5]
void Feedback::validateRating(int value, const string& fieldName) {
    if (value < 1 || value > 5) {  // Nếu nhỏ hơn 1 hoặc lớn hơn 5 -> ném InvalidRatingException
        throw InvalidRatingException(fieldName + " phai nam trong khoang tu 1 den 5!");
    }
}

// Hàm protected kẹp điểm quy đổi (sau khi trừ điểm phạt) luôn nằm gọn trong [1.0, 5.0]
double Feedback::clampScore(double score) {
    if (score < 1.0) return 1.0;  // Chặn dưới: không cho âm hoặc dưới 1.0
    if (score > 5.0) return 5.0;  // Chặn trên: không cho vượt quá 5.0
    return score;                 // Hợp lệ thì trả nguyên giá trị
}

// Hàm protected mã hóa ký tự đặc biệt ('|', '\', '\n') trước khi ghi xuống file text
// Mục đích: vì file dùng dấu '|' để ngăn cách các cột, nếu bình luận có '|' mà không đổi
// thành '\|' thì lúc đọc file lại sẽ bị tách nhầm cột!
string Feedback::escapeField(const string& input) {
    string out;                                 // Chuỗi kết quả đã làm sạch
    for (size_t i = 0; i < input.size(); ++i) { // Duyệt từng ký tự trong chuỗi gốc
        char c = input[i];                      // Lấy ký tự tại vị trí i
        if (c == '\\') {
            out += "\\\\";                      // Đổi 1 dấu '\' thành 2 dấu '\\'
        } else if (c == '|') {
            out += "\\|";                       // Đổi '|' thành '\|' để không tách nhầm cột
        } else if (c == '\n') {
            out += "\\n";                       // Đổi ký tự xuống dòng thành 2 chữ "\n"
        } else if (c != '\r') {                 // Bỏ qua ký tự '\r' thừa trên Windows
            out.push_back(c);                   // Ký tự thường giữ nguyên
        }
    }
    return out;                                 // Trả về chuỗi an toàn để ghi file
}

// Duyệt đánh giá công khai: chỉ đổi khi đang ở trạng thái Pending
void Feedback::approve() {
    if (status_ == FeedbackStatus::Pending) {
        status_ = FeedbackStatus::Approved;
    }
}

// Gắn cờ cần xử lý gấp: chỉ đổi nếu sự cố chưa được giải quyết xong (Resolved)
void Feedback::escalate() {
    if (status_ != FeedbackStatus::Resolved) {
        status_ = FeedbackStatus::Escalated;
    }
}

// Tăng lượt bình chọn "Hữu ích" lên +1
void Feedback::markHelpful() {
    ++helpfulVotes_;
}

// Cập nhật nội dung bình luận mới (phục vụ chức năng Update trong CRUD)
void Feedback::setComment(const string& newComment) {
    comment_ = newComment;
}

// Cửa hàng trả lời bình luận của khách (không cho phép gửi câu trả lời rỗng)
void Feedback::replyByStore(const string& reply) {
    if (reply.empty()) {
        throw InvalidFeedbackDataException("Noi dung phan hoi cua cua hang khong duoc de trong!");
    }
    storeReply_ = reply;  // Lưu nội dung phản hồi vào biến private
}

// Đóng sự cố đã giải quyết xong: trả về true nếu đóng thành công, false nếu đã đóng rồi
bool Feedback::resolve(const string& note) {
    if (note.empty()) {                     // Bắt buộc nhân viên ghi rõ đã xử lý thế nào
        throw InvalidFeedbackDataException("Ghi chu ket qua xu ly khong duoc de trong!");
    }
    if (status_ == FeedbackStatus::Resolved) {
        return false;                       // Đã đóng từ trước -> không đóng lặp lại
    }
    resolutionNote_ = note;                 // Lưu ghi chú kết quả xử lý
    status_ = FeedbackStatus::Resolved;     // Đổi trạng thái sang Resolved
    return true;
}

// Khôi phục lại trạng thái cũ của đánh giá khi loadFromFile() đọc dữ liệu từ file text
void Feedback::restoreState(FeedbackStatus status, int helpfulVotes,
                            const string& reply, const string& note) {
    status_ = status;                                       // Khôi phục trạng thái
    helpfulVotes_ = (helpfulVotes >= 0) ? helpfulVotes : 0; // Tránh số vote âm nếu file bị sửa sai
    storeReply_ = reply;                                    // Khôi phục phản hồi của quán
    resolutionNote_ = note;                                 // Khôi phục ghi chú xử lý
}

// ============================================================================
// HÀM HIỂN THỊ CHUẨN (Template Method Pattern — gọi các hàm đa hình bên trong)
// Lớp cha lo khung trên & khung dưới giống nhau; ở giữa gọi hàm ảo `displayDetails()`
// để từng lớp con tự in phần thông số riêng của mình ra màn hình!
// ============================================================================
void Feedback::display() const {
    ios::fmtflags oldFlags = cout.flags();  // Lưu trạng thái định dạng cũ của cout
    streamsize oldPrec = cout.precision();  // Lưu số chữ số thập phân cũ để khôi phục sau

    // 1. In phần đầu chung (gọi hàm đa hình getType() và evaluateSeverity())
    cout << "[" << getType() << "] #" << id_
         << " | Status: " << statusToString(status_)
         << " | Severity: " << severityToString(evaluateSeverity()) << "\n";
    cout << "San pham / Chi nhanh: " << targetName_
         << " | Khach hang: " << reviewerName_ << "\n";
    cout << "Sao goc: " << rating_ << "/5"
         << " | Diem quy doi: " << fixed << setprecision(2) << calculateScore() << "/5.00\n";

    // 2. [Lesson 5 - Đa hình]: Gọi hàm thuần ảo -> tự nhảy vào code của đúng lớp con
    displayDetails();

    // 3. In phần chân trang chung (bình luận, lượt vote, điểm thưởng, hướng xử lý...)
    cout << "Binh luan: " << (comment_.empty() ? "(khong co)" : comment_) << "\n";
    cout << "Luot huu ich: " << helpfulVotes_ << " vote(s) | Diem thuong: +"
         << calculateRewardPoints() << " diem\n";  // Gọi hàm đa hình calculateRewardPoints()

    // Chỉ hiện gợi ý hướng xử lý khi có sự cố (khác Normal) và chưa được đóng (khác Resolved)
    if (evaluateSeverity() != SeverityLevel::Normal && status_ != FeedbackStatus::Resolved) {
        cout << ">>> HUONG XU LY: " << generateActionPlan() << "\n";
    }
    if (!storeReply_.empty()) {             // Nếu cửa hàng đã trả lời thì in ra
        cout << "Phan hoi cua hang: " << storeReply_ << "\n";
    }
    if (!resolutionNote_.empty()) {         // Nếu đã đóng sự cố thì in ghi chú kết quả
        cout << "Ket qua xu ly: " << resolutionNote_ << "\n";
    }

    cout.flags(oldFlags);                   // Trả lại định dạng ban đầu cho cout
    cout.precision(oldPrec);
}

// Đóng gói toàn bộ đối tượng thành 1 dòng chữ ngăn cách bởi dấu '|' để lưu xuống file .txt
string Feedback::serialize() const {
    return getTag() + "|" +                             // Cột 0: Nhãn nhận diện lớp con
           escapeField(id_) + "|" +                     // Cột 1: Mã ID
           escapeField(reviewerName_) + "|" +           // Cột 2: Tên khách hàng
           escapeField(targetName_) + "|" +             // Cột 3: Tên sản phẩm/chi nhánh
           to_string(rating_) + "|" +                   // Cột 4: Số sao gốc (1..5)
           escapeField(comment_) + "|" +                // Cột 5: Bình luận
           to_string(static_cast<int>(status_)) + "|" + // Cột 6: Mã số trạng thái (0..3)
           to_string(helpfulVotes_) + "|" +             // Cột 7: Lượt vote hữu ích
           escapeField(storeReply_) + "|" +             // Cột 8: Phản hồi cửa hàng
           escapeField(resolutionNote_) + "|" +         // Cột 9: Ghi chú kết quả xử lý
           serializeDetails();                          // Cột 10+: Các trường riêng của từng lớp con
}

// --- [feedback\RentalFeedback.cpp] ---
// ============================================================================
// RentalFeedback.cpp — Cài đặt lớp trung gian Tầng 1 cho nhóm dịch vụ Cho thuê
// ============================================================================


// [Lesson 4 - Slide 25]: Gọi constructor lớp cha Feedback(info) bằng danh sách khởi tạo ':'
RentalFeedback::RentalFeedback(const FeedbackInfo& info, int rentalDays, bool durationEnough)
    : Feedback(info),                   // Khởi tạo 9 biến chung ở lớp cha Feedback trước
      rentalDays_(rentalDays),          // Gán số ngày thuê vào biến private
      durationEnough_(durationEnough) { // Gán trạng thái thời lượng thuê đủ/thiếu
    if (rentalDays_ <= 0) {             // Ràng buộc nghiệp vụ: không thể thuê <= 0 ngày
        throw InvalidRatingException("So ngay thue phai lon hon 0!");
    }
}

// Setter cập nhật số ngày thuê có kiểm tra an toàn (chống gán số âm hoặc 0)
void RentalFeedback::setRentalDays(int rentalDays) {
    if (rentalDays <= 0) {
        throw InvalidRatingException("So ngay thue phai lon hon 0!");
    }
    rentalDays_ = rentalDays;  // Hợp lệ mới cho phép ghi đè
}

// Setter cập nhật lại đánh giá thời lượng thuê có đủ không
void RentalFeedback::setDurationEnough(bool durationEnough) {
    durationEnough_ = durationEnough;
}

// --- [feedback\ComicRentalFeedback.cpp] ---
// ============================================================================
// ComicRentalFeedback.cpp — Cài đặt chi tiết lớp Đánh giá THUÊ truyện tranh
// ============================================================================



// Constructor: gọi lớp cha tầng 1 RentalFeedback trước, sau đó gán & kiểm tra 3 biến riêng
ComicRentalFeedback::ComicRentalFeedback(const FeedbackInfo& info, int rentalDays,
                                         bool durationEnough, int bookCondition,
                                         bool reportedDamage, const string& damageNote)
    : RentalFeedback(info, rentalDays, durationEnough), // Khởi tạo lớp cha RentalFeedback (và Feedback)
      bookCondition_(bookCondition),                    // Gán điểm tình trạng sách thuê (1..5)
      reportedDamage_(reportedDamage),                  // Gán cờ báo sách hỏng (true/false)
      damageNote_(damageNote) {                         // Gán ghi chú mô tả chỗ hỏng
    validateRating(bookCondition_, "Diem tinh trang sach");  // Kiểm tra điểm nằm trong [1..5]
    // Ràng buộc nghiệp vụ: đã báo sách hỏng thì phải có ghi chú chỗ hỏng để nhân viên tìm sửa
    if (reportedDamage_ && damageNote_.empty()) {
        throw InvalidFeedbackDataException("Can mo ta chi tiet tinh trang hong khi bao sach bi hong!");
    }
}

// [Lesson 5 - Đa hình]: Công thức tính điểm riêng cho Thuê truyện (tình trạng sách chiếm 45%)
double ComicRentalFeedback::calculateScore() const {
    double durationScore = isDurationEnough() ? 5.0 : 2.5;  // Đủ thời gian đọc = 5đ, ngắn = 2.5đ
    double score = 0.45 * bookCondition_ + 0.35 * getRating() + 0.20 * durationScore;
    if (reportedDamage_) {
        score -= 0.75;  // Trừ nặng 0.75 điểm nếu cuốn truyện cho thuê bị hư hỏng
    }
    return clampScore(score);  // Kẹp điểm trong [1.0, 5.0]
}

// Đánh giá mức độ nghiêm trọng: sách vừa bị báo hỏng vừa quá nát (<= 1) -> Critical
SeverityLevel ComicRentalFeedback::evaluateSeverity() const {
    if (reportedDamage_ && bookCondition_ <= 1) return SeverityLevel::Critical; // Xử lý ngay lập tức
    if (reportedDamage_) return SeverityLevel::High;                            // Có báo hỏng -> mức High
    if (bookCondition_ <= 2 || getRating() <= 2) return SeverityLevel::Low;     // Sách hơi cũ -> mức Low
    return SeverityLevel::Normal;                                               // Bình thường
}

// Gợi ý hướng xử lý cho nhân viên kho sách thuê
string ComicRentalFeedback::generateActionPlan() const {
    if (reportedDamage_) {
        return "Rut cuon truyen khoi ke thue de sua chua/dan gay (" + damageNote_ + ").";
    }
    if (bookCondition_ <= 2) return "Kiem tra do cu cua sach thue va chuan bi cuon thay the.";
    if (getRating() <= 2)    return "Xem xet lai thoi han cho thue hoac chat luong ke sach.";
    return "Khong can xu ly.";
}

// [Lesson 5 - Đa hình]: Điểm thưởng tích lũy khi đánh giá thuê truyện tranh
int ComicRentalFeedback::calculateRewardPoints() const {
    int pts = 10;                             // Điểm cơ bản
    if (reportedDamage_) pts += 15;           // Báo cáo trung thực sách rách giúp quán sửa kịp -> +15đ
    if (!getComment().empty()) pts += 5;      // Có bình luận góp ý -> +5đ
    return pts;
}

// In chi tiết riêng của Thuê truyện tranh (lấy thêm ngày thuê từ lớp cha RentalFeedback)
void ComicRentalFeedback::displayDetails() const {
    cout << "Chi tiet Thue truyen: Tinh trang=" << bookCondition_ << "/5"
         << ", Thoi gian=" << getRentalDays() << " ngay ("
         << (isDurationEnough() ? "Du doc" : "Hoi ngan") << ")"
         << ", Bao hong=" << (reportedDamage_ ? "Co" : "Khong") << "\n";
    if (reportedDamage_) {                    // Chỉ in dòng ghi chú hỏng nếu khách có báo hỏng
        cout << "Ghi chu hong hoc: " << damageNote_ << "\n";
    }
}

// Đóng gói dữ liệu riêng (gồm 2 biến của RentalFeedback + 3 biến của ComicRentalFeedback)
string ComicRentalFeedback::serializeDetails() const {
    return to_string(getRentalDays()) + "|" +       // Cột 10: số ngày thuê
           (isDurationEnough() ? "1" : "0") + "|" + // Cột 11: thời lượng đủ (1/0)
           to_string(bookCondition_) + "|" +        // Cột 12: điểm tình trạng sách
           (reportedDamage_ ? "1" : "0") + "|" +    // Cột 13: có báo hỏng không (1/0)
           escapeField(damageNote_);                // Cột 14: ghi chú vết hỏng
}

// --- [feedback\BoardGameRentalFeedback.cpp] ---
// ============================================================================
// BoardGameRentalFeedback.cpp — Cài đặt chi tiết lớp Đánh giá THUÊ Board Game
// ============================================================================



// Constructor: gọi lớp cha RentalFeedback trước, sau đó kiểm tra 3 thuộc tính riêng
BoardGameRentalFeedback::BoardGameRentalFeedback(const FeedbackInfo& info, int rentalDays,
                                                 bool durationEnough, int completeness,
                                                 int rulebookClarity, const string& missingPieces)
    : RentalFeedback(info, rentalDays, durationEnough), // Khởi tạo lớp cha tầng 1 RentalFeedback
      completeness_(completeness),                      // Gán điểm độ đầy đủ linh kiện (1..5)
      rulebookClarity_(rulebookClarity),                // Gán điểm luật chơi dễ hiểu (1..5)
      missingPieces_(missingPieces) {                   // Gán tên linh kiện thiếu (rỗng = đủ)
    validateRating(completeness_, "Diem do day du linh kien");
    validateRating(rulebookClarity_, "Diem luat choi de hieu");
    // Ràng buộc logic thông minh: nếu khách đã báo thiếu linh kiện thì điểm đầy đủ không thể là 5/5 -> tự hạ còn 4
    if (!missingPieces_.empty() && completeness_ == 5) {
        completeness_ = 4;
    }
}

// [Lesson 5 - Đa hình]: Công thức tính điểm riêng cho Thuê Board Game (đầy đủ linh kiện chiếm 45%)
double BoardGameRentalFeedback::calculateScore() const {
    double durationScore = isDurationEnough() ? 5.0 : 2.5;
    double score = 0.45 * completeness_ + 0.25 * rulebookClarity_ +
                   0.15 * durationScore + 0.15 * getRating();
    if (!missingPieces_.empty()) {
        score -= 1.0;  // Thiếu quân cờ/xúc xắc làm hỏng trải nghiệm chơi -> phạt nặng -1.0 điểm
    }
    return clampScore(score);
}

// Đánh giá mức nghiêm trọng: thiếu linh kiện -> Critical (phải cách ly hộp game ngay)
SeverityLevel BoardGameRentalFeedback::evaluateSeverity() const {
    if (!missingPieces_.empty()) return SeverityLevel::Critical;              // Thiếu linh kiện -> Critical
    if (completeness_ <= 2) return SeverityLevel::High;                       // Độ đầy đủ quá thấp -> High
    if (rulebookClarity_ <= 2 || getRating() <= 2) return SeverityLevel::Low; // Luật khó hiểu -> Low
    return SeverityLevel::Normal;
}

// Gợi ý hướng xử lý cho nhân viên kiểm kê hộp Board Game
string BoardGameRentalFeedback::generateActionPlan() const {
    if (!missingPieces_.empty()) {
        return "Cach ly hop board game va bo sung linh kien thieu: [" + missingPieces_ + "].";
    }
    if (completeness_ <= 2)    return "Kiem ke lai toan bo quan co/la bai trong hop truoc khi cho thue tiep.";
    if (rulebookClarity_ <= 2) return "In them to tom tat luat choi tieng Viet dat vao trong hop.";
    return "Khong can xu ly.";
}

// [Lesson 5 - Đa hình]: Điểm thưởng tích lũy khi đánh giá thuê Board Game
int BoardGameRentalFeedback::calculateRewardPoints() const {
    int pts = 15;                             // Kiểm kê hộp Board Game tỉ mỉ -> thưởng cơ bản +15đ
    if (!missingPieces_.empty()) pts += 15;   // Báo rõ linh kiện thiếu giúp quán bổ sung kịp -> +15đ
    if (!getComment().empty()) pts += 5;      // Có nhận xét chi tiết -> +5đ
    return pts;
}

// In chi tiết riêng của Thuê Board Game
void BoardGameRentalFeedback::displayDetails() const {
    cout << "Chi tiet Thue Board Game: Day du=" << completeness_ << "/5"
         << ", Luat choi=" << rulebookClarity_ << "/5"
         << ", Thoi gian=" << getRentalDays() << " ngay ("
         << (isDurationEnough() ? "Du choi" : "Hoi ngan") << ")\n";
    if (!missingPieces_.empty()) {            // Chỉ in dòng thiếu linh kiện nếu có báo thiếu
        cout << "Linh kien bi thieu: " << missingPieces_ << "\n";
    }
}

// Đóng gói 5 trường riêng (2 trường của RentalFeedback + 3 trường của BoardGameRentalFeedback)
string BoardGameRentalFeedback::serializeDetails() const {
    return to_string(getRentalDays()) + "|" +       // Cột 10: số ngày thuê
           (isDurationEnough() ? "1" : "0") + "|" + // Cột 11: thời lượng đủ (1/0)
           to_string(completeness_) + "|" +         // Cột 12: điểm độ đầy đủ linh kiện
           to_string(rulebookClarity_) + "|" +      // Cột 13: điểm luật chơi dễ hiểu
           escapeField(missingPieces_);             // Cột 14: mô tả linh kiện bị thiếu
}

// --- [feedback\ServiceFeedback.cpp] ---
// ============================================================================
// ServiceFeedback.cpp — Cài đặt lớp trung gian Tầng 1 cho nhóm Dịch vụ tại quán
// ============================================================================


// Constructor: gọi lớp cha Feedback(info) trước, rồi kiểm tra 2 thuộc tính chung của nhóm Dịch vụ
ServiceFeedback::ServiceFeedback(const FeedbackInfo& info, int staffAttitude, int waitTimeMinutes)
    : Feedback(info),                    // Khởi tạo phần chung ở lớp cha Feedback
      staffAttitude_(staffAttitude),     // Gán điểm thái độ nhân viên (1..5)
      waitTimeMinutes_(waitTimeMinutes) {// Gán số phút khách phải chờ (>= 0)
    // Dùng hàm protected validateRating() kế thừa từ lớp cha để kiểm tra [1..5]
    validateRating(staffAttitude_, "Diem thai do nhan vien / nguoi phu trach");
    if (waitTimeMinutes_ < 0) {          // Không cho phép thời gian chờ bị âm
        throw InvalidRatingException("Thoi gian cho tai quan (phut) khong duoc am!");
    }
}

// Cập nhật điểm thái độ nhân viên (kiểm tra nằm trong [1..5] trước khi gán)
void ServiceFeedback::setStaffAttitude(int staffAttitude) {
    validateRating(staffAttitude, "Diem thai do nhan vien / nguoi phu trach");
    staffAttitude_ = staffAttitude;
}

// Cập nhật thời gian chờ tại quán (cấm số âm)
void ServiceFeedback::setWaitTimeMinutes(int waitTimeMinutes) {
    if (waitTimeMinutes < 0) {
        throw InvalidRatingException("Thoi gian cho tai quan (phut) khong duoc am!");
    }
    waitTimeMinutes_ = waitTimeMinutes;
}

// --- [feedback\TableSessionFeedback.cpp] ---
// ============================================================================
// TableSessionFeedback.cpp — Cài đặt chi tiết lớp Đánh giá CHƠI TẠI BÀN / CAFE
// ============================================================================



// Constructor: truyền gameMasterRating & waitTimeMinutes lên lớp cha ServiceFeedback
TableSessionFeedback::TableSessionFeedback(const FeedbackInfo& info, const string& tableCode,
                                           int gameMasterRating, int ambienceRating, int waitTimeMinutes)
    : ServiceFeedback(info, gameMasterRating, waitTimeMinutes), // Khởi tạo phần chung nhóm Dịch vụ
      tableCode_(tableCode),                                    // Gán mã bàn (VD: "B04")
      ambienceRating_(ambienceRating) {                         // Gán điểm không gian quán (1..5)
    if (tableCode_.empty()) {                                   // Cấm mã bàn bỏ trống
        throw InvalidFeedbackDataException("Ma so ban khong duoc de trong!");
    }
    validateRating(ambienceRating_, "Diem khong gian quan");    // Kiểm tra điểm không gian [1..5]
}

// [Lesson 5 - Đa hình]: Công thức tính điểm riêng (có trừ phạt nếu khách chờ bàn quá lâu)
double TableSessionFeedback::calculateScore() const {
    double score = 0.45 * getGameMasterRating() + 0.35 * ambienceRating_ + 0.20 * getRating();
    if (getWaitTimeMinutes() > 15) score -= 0.40; // Chờ > 15 phút -> trừ 0.4 điểm
    if (getWaitTimeMinutes() > 30) score -= 0.50; // Chờ > 30 phút -> trừ thêm 0.5 điểm nữa
    return clampScore(score);                     // Kẹp điểm luôn nằm trong [1.0, 5.0]
}

// Đánh giá mức nghiêm trọng: Game Master kém (<= 2) hoặc chờ bàn > 30 phút -> mức High
SeverityLevel TableSessionFeedback::evaluateSeverity() const {
    if (getGameMasterRating() <= 2 || getWaitTimeMinutes() > 30) return SeverityLevel::High;
    if (ambienceRating_ <= 2 || getRating() <= 2) return SeverityLevel::Low;
    return SeverityLevel::Normal;
}

// Gợi ý hướng xử lý cho quản lý ca trực tại quán
string TableSessionFeedback::generateActionPlan() const {
    if (getGameMasterRating() <= 2) return "Dao tao lai ky nang huong dan cua nhan vien tai ban " + tableCode_ + ".";
    if (getWaitTimeMinutes() > 30)  return "Bo sung nhan su gio cao diem de giam thoi gian cho ban.";
    if (ambienceRating_ <= 2)       return "Kiem tra anh sang, dieu hoa va do on tai khu vuc ban " + tableCode_ + ".";
    return "Khong can xu ly.";
}

// [Lesson 5 - Đa hình]: Tính điểm thưởng tích lũy khi đánh giá trải nghiệm tại bàn
int TableSessionFeedback::calculateRewardPoints() const {
    int pts = 10;                          // Điểm cơ bản
    if (!getComment().empty()) pts += 5;   // Có bình luận góp ý -> thưởng thêm +5đ
    if (getHelpfulVotes() >= 2) pts += 5;  // Đánh giá được >= 2 người vote hữu ích -> thưởng thêm +5đ
    return pts;
}

// In dòng thông tin riêng của Chơi tại bàn (được Feedback::display() gọi tự động)
void TableSessionFeedback::displayDetails() const {
    cout << "Chi tiet Tai ban (" << tableCode_ << "): GameMaster=" << getGameMasterRating()
         << "/5, Khong gian=" << ambienceRating_ << "/5, Cho ban=" << getWaitTimeMinutes() << " phut\n";
}

// Đóng gói 4 thông số riêng thành chuỗi ngăn cách bởi '|' để lưu xuống file text
string TableSessionFeedback::serializeDetails() const {
    return escapeField(tableCode_) + "|" +         // Cột 10: mã bàn
           to_string(getGameMasterRating()) + "|" +// Cột 11: điểm Game Master
           to_string(ambienceRating_) + "|" +      // Cột 12: điểm không gian quán
           to_string(getWaitTimeMinutes());        // Cột 13: thời gian chờ bàn (phút)
}

// --- [feedback\MembershipFeedback.cpp] ---
// ============================================================================
// MembershipFeedback.cpp — Cài đặt chi tiết lớp Đánh giá GÓI HỘI VIÊN tại quán
// ============================================================================



// Constructor: gọi lớp trung gian ServiceFeedback trước, rồi kiểm tra 3 thuộc tính riêng
MembershipFeedback::MembershipFeedback(const FeedbackInfo& info, int staffAttitude,
                                       int waitTimeMinutes, const string& tierName,
                                       int benefitRating, bool wouldRenew)
    : ServiceFeedback(info, staffAttitude, waitTimeMinutes), // Gọi constructor lớp cha Tầng 1
      tierName_(tierName),                                   // Gán hạng thẻ (VD: "VIP")
      benefitRating_(benefitRating),                         // Gán điểm quyền lợi ưu đãi (1..5)
      wouldRenew_(wouldRenew) {                              // Gán cờ gia hạn kỳ sau
    if (tierName_.empty()) {                                 // Cấm bỏ trống tên hạng thẻ
        throw InvalidFeedbackDataException("Ten hang the hoi vien khong duoc de trong!");
    }
    validateRating(benefitRating_, "Diem hai long quyen loi hoi vien");
}

// [Lesson 5 - Đa hình]: Công thức tính điểm riêng cho Gói Hội viên (quyền lợi chiếm 45%)
double MembershipFeedback::calculateScore() const {
    double score = 0.45 * benefitRating_ + 0.35 * getStaffAttitude() + 0.20 * getRating();
    if (!wouldRenew_) score -= 0.70;              // Không muốn gia hạn nữa -> trừ 0.7 điểm
    if (getWaitTimeMinutes() > 15) score -= 0.30; // Chờ làm/kích hoạt thẻ > 15 phút -> trừ 0.3 điểm
    return clampScore(score);
}

// Đánh giá mức nghiêm trọng: hội viên VIP không gia hạn hoặc thái độ NV kém -> mức High
SeverityLevel MembershipFeedback::evaluateSeverity() const {
    if (!wouldRenew_ && (tierName_ == "VIP" || benefitRating_ <= 2)) return SeverityLevel::High;
    if (getStaffAttitude() <= 2) return SeverityLevel::High;
    if (!wouldRenew_ || benefitRating_ <= 2 || getRating() <= 2) return SeverityLevel::Low;
    return SeverityLevel::Normal;
}

// Gợi ý hướng xử lý cho quản lý giữ chân khách hàng hội viên
string MembershipFeedback::generateActionPlan() const {
    if (!wouldRenew_ && tierName_ == "VIP") {
        return "Lien he cham soc rieng hoi vien VIP va tang uu dai gia han goi.";
    }
    if (getStaffAttitude() <= 2) {
        return "Chan chinh quy trinh tu van va thai do nhan vien quay dang ky hoi vien.";
    }
    if (benefitRating_ <= 2 || !wouldRenew_) {
        return "Ra soat lai chinh sach uu dai/mien coc cho goi hoi vien " + tierName_ + ".";
    }
    return "Khong can xu ly.";
}

// [Lesson 5 - Đa hình]: Điểm thưởng tích lũy khi đánh giá gói hội viên
int MembershipFeedback::calculateRewardPoints() const {
    int pts = (tierName_ == "VIP") ? 20 : 12;  // Hội viên VIP góp ý thưởng 20đ, gói thường 12đ
    if (wouldRenew_) pts += 5;                 // Khách tiếp tục gia hạn -> thưởng thêm +5đ
    if (!getComment().empty()) pts += 5;       // Có bình luận đóng góp -> thưởng thêm +5đ
    return pts;
}

// In dòng thông tin riêng của Gói Hội viên
void MembershipFeedback::displayDetails() const {
    cout << "Chi tiet Hoi vien (Goi " << tierName_ << "): Quyen loi=" << benefitRating_
         << "/5, Thai do NV=" << getStaffAttitude() << "/5, Cho lam the="
         << getWaitTimeMinutes() << " phut | Gia han tiep: "
         << (wouldRenew_ ? "Co" : "Khong") << "\n";
}

// Đóng gói 5 trường riêng (2 trường của ServiceFeedback + 3 trường của MembershipFeedback)
string MembershipFeedback::serializeDetails() const {
    return to_string(getStaffAttitude()) + "|" +   // Cột 10: điểm thái độ nhân viên
           to_string(getWaitTimeMinutes()) + "|" + // Cột 11: phút chờ làm thẻ
           escapeField(tierName_) + "|" +          // Cột 12: tên hạng thẻ
           to_string(benefitRating_) + "|" +       // Cột 13: điểm quyền lợi
           (wouldRenew_ ? "1" : "0");              // Cột 14: có gia hạn không (1/0)
}

// --- [feedback\CafeDrinkFeedback.cpp] ---
// ============================================================================
// CafeDrinkFeedback.cpp — Cài đặt chi tiết lớp Đánh giá ĐỒ UỐNG & SNACK tại quán
// ============================================================================



// Constructor: gọi lớp trung gian ServiceFeedback trước, rồi kiểm tra 3 biến riêng của Quầy Cafe
CafeDrinkFeedback::CafeDrinkFeedback(const FeedbackInfo& info, int staffAttitude,
                                     int waitTimeMinutes, const string& menuItem,
                                     int tasteRating, int priceValueRating)
    : ServiceFeedback(info, staffAttitude, waitTimeMinutes), // Gọi lớp cha Tầng 1
      menuItem_(menuItem),                                   // Gán tên món nước / snack
      tasteRating_(tasteRating),                             // Gán điểm hương vị (1..5)
      priceValueRating_(priceValueRating) {                  // Gán điểm giá cả hợp lý (1..5)
    if (menuItem_.empty()) {                                 // Cấm bỏ trống tên món
        throw InvalidFeedbackDataException("Ten mon nuoc / snack khong duoc de trong!");
    }
    validateRating(tasteRating_, "Diem huong vi do uong/snack");
    validateRating(priceValueRating_, "Diem gia ca hop ly");
}

// [Lesson 5 - Đa hình]: Công thức tính điểm riêng cho Đồ uống & Snack (hương vị chiếm 45%)
double CafeDrinkFeedback::calculateScore() const {
    double score = 0.45 * tasteRating_ + 0.25 * priceValueRating_ +
                   0.15 * getStaffAttitude() + 0.15 * getRating();
    if (getWaitTimeMinutes() > 15) score -= 0.40; // Chờ ra nước > 15 phút -> trừ 0.4 điểm
    if (getWaitTimeMinutes() > 25) score -= 0.50; // Chờ ra nước > 25 phút -> trừ thêm 0.5 điểm
    return clampScore(score);
}

// Đánh giá mức nghiêm trọng: hương vị <= 1 (nghi ngờ hỏng nguyên liệu / mất vệ sinh) -> Critical
SeverityLevel CafeDrinkFeedback::evaluateSeverity() const {
    if (tasteRating_ <= 1) return SeverityLevel::Critical;
    if (tasteRating_ <= 2 || getStaffAttitude() <= 2 || getWaitTimeMinutes() > 25) return SeverityLevel::High;
    if (priceValueRating_ <= 2 || getRating() <= 2) return SeverityLevel::Low;
    return SeverityLevel::Normal;
}

// Gợi ý hướng xử lý cho quầy pha chế
string CafeDrinkFeedback::generateActionPlan() const {
    if (tasteRating_ <= 1) {
        return "Kiem tra ngay chat luong nguyen lieu va cong thuc pha che mon " + menuItem_ + "!";
    }
    if (getWaitTimeMinutes() > 25) {
        return "Toi uu quy trinh ra mon gio cao diem tai quay Cafe.";
    }
    if (getStaffAttitude() <= 2) {
        return "Nhac nho thai do phuc vu cua nhan vien quay Cafe.";
    }
    if (tasteRating_ <= 2 || priceValueRating_ <= 2) {
        return "Dieu chinh lai cong thuc hoac gia ban cho mon " + menuItem_ + ".";
    }
    return "Khong can xu ly.";
}

// [Lesson 5 - Đa hình]: Điểm thưởng tích lũy khi đánh giá đồ uống tại quán
int CafeDrinkFeedback::calculateRewardPoints() const {
    int pts = 10;                        // Điểm cơ bản
    if (!getComment().empty()) pts += 5; // Có viết bình luận góp ý về món -> +5đ
    return pts;
}

// In dòng thông tin riêng của Đồ uống & Snack
void CafeDrinkFeedback::displayDetails() const {
    cout << "Chi tiet Quay Cafe (" << menuItem_ << "): Huong vi=" << tasteRating_
         << "/5, Gia ca=" << priceValueRating_ << "/5, Phuc vu=" << getStaffAttitude()
         << "/5, Cho mon=" << getWaitTimeMinutes() << " phut\n";
}

// Đóng gói 5 trường riêng (2 trường của ServiceFeedback + 3 trường của CafeDrinkFeedback)
string CafeDrinkFeedback::serializeDetails() const {
    return to_string(getStaffAttitude()) + "|" +   // Cột 10: điểm thái độ pha chế/phục vụ
           to_string(getWaitTimeMinutes()) + "|" + // Cột 11: số phút chờ ra món
           escapeField(menuItem_) + "|" +          // Cột 12: tên món nước/snack
           to_string(tasteRating_) + "|" +         // Cột 13: điểm hương vị
           to_string(priceValueRating_);           // Cột 14: điểm giá cả hợp lý
}

// --- [feedback\SupportFeedback.cpp] ---
// ============================================================================
// SupportFeedback.cpp — Cài đặt chi tiết lớp Đánh giá HỖ TRỢ ĐỔI TRẢ TẠI QUẦY
// ============================================================================



// Constructor: gọi lớp trung gian ServiceFeedback trước, rồi kiểm tra 3 biến riêng
SupportFeedback::SupportFeedback(const FeedbackInfo& info, int staffAttitude,
                                 int waitTimeMinutes, const string& issueCategory,
                                 int fairnessRating, bool resolvedAtCounter)
    : ServiceFeedback(info, staffAttitude, waitTimeMinutes), // Khởi tạo phần chung nhóm Dịch vụ
      issueCategory_(issueCategory),                         // Gán loại vấn đề hỗ trợ
      fairnessRating_(fairnessRating),                       // Gán điểm giải quyết thỏa đáng (1..5)
      resolvedAtCounter_(resolvedAtCounter) {                // Gán cờ đã giải quyết xong tại quầy chưa
    if (issueCategory_.empty()) {                            // Cấm bỏ trống loại sự cố hỗ trợ
        throw InvalidFeedbackDataException("Loai van de ho tro khong duoc de trong!");
    }
    validateRating(fairnessRating_, "Diem muc do giai quyet thoa dang");
}

// [Lesson 5 - Đa hình]: Công thức tính điểm riêng cho Hỗ trợ đổi trả tại quầy
double SupportFeedback::calculateScore() const {
    double score = 0.45 * fairnessRating_ + 0.35 * getStaffAttitude() + 0.20 * getRating();
    if (!resolvedAtCounter_) score -= 0.80;       // Chưa giải quyết xong tại quầy -> trừ 0.8 điểm
    if (getWaitTimeMinutes() > 20) score -= 0.40; // Chờ xử lý lâu hơn 20 phút -> trừ 0.4 điểm
    return clampScore(score);
}

// Đánh giá mức nghiêm trọng: chưa xong tại quầy VÀ mức thỏa đáng <= 2 -> Critical (quản lý xử lý gấp)
SeverityLevel SupportFeedback::evaluateSeverity() const {
    if (!resolvedAtCounter_ && fairnessRating_ <= 2) return SeverityLevel::Critical;
    if (!resolvedAtCounter_ || getStaffAttitude() <= 2 || fairnessRating_ <= 2) return SeverityLevel::High;
    if (getWaitTimeMinutes() > 20 || getRating() <= 2) return SeverityLevel::Low;
    return SeverityLevel::Normal;
}

// Gợi ý hướng xử lý cho quản lý cửa hàng
string SupportFeedback::generateActionPlan() const {
    if (!resolvedAtCounter_) {
        return "Quan ly truc tiep lien he xu ly dut diem khieu nai [" + issueCategory_ + "] trong 24h.";
    }
    if (getStaffAttitude() <= 2) {
        return "Dao tao lai quy tac giao tiep khi xu ly doi tra/khieu nai tai quay.";
    }
    if (fairnessRating_ <= 2) {
        return "Ra soat lai quy dinh doi tra/den bu cho nhom su co [" + issueCategory_ + "].";
    }
    return "Khong can xu ly.";
}

// [Lesson 5 - Đa hình]: Điểm thưởng tích lũy khi khách phản hồi chất lượng hỗ trợ tại quầy
int SupportFeedback::calculateRewardPoints() const {
    int pts = 15;                         // Khuyến khích khách góp ý khâu CSKH -> cơ bản +15đ
    if (!getComment().empty()) pts += 10; // Có góp ý chi tiết -> thưởng thêm +10đ
    return pts;
}

// In dòng thông tin riêng của Hỗ trợ tại quầy
void SupportFeedback::displayDetails() const {
    cout << "Chi tiet Ho tro (" << issueCategory_ << "): Thoa dang=" << fairnessRating_
         << "/5, Thai do NV=" << getStaffAttitude() << "/5, Cho xu ly="
         << getWaitTimeMinutes() << " phut | Xong tai quay: "
         << (resolvedAtCounter_ ? "Co" : "Chua") << "\n";
}

// Đóng gói 5 trường riêng (2 trường của ServiceFeedback + 3 trường của SupportFeedback)
string SupportFeedback::serializeDetails() const {
    return to_string(getStaffAttitude()) + "|" +   // Cột 10: điểm thái độ nhân viên CSKH
           to_string(getWaitTimeMinutes()) + "|" + // Cột 11: số phút chờ xử lý
           escapeField(issueCategory_) + "|" +     // Cột 12: loại vấn đề hỗ trợ
           to_string(fairnessRating_) + "|" +      // Cột 13: điểm mức độ thỏa đáng
           (resolvedAtCounter_ ? "1" : "0");       // Cột 14: đã xong tại quầy chưa (1/0)
}

// --- [feedback\ComicPurchaseFeedback.cpp] ---
// ============================================================================
// ComicPurchaseFeedback.cpp — Cài đặt chi tiết lớp Đánh giá MUA truyện tranh
// ============================================================================



// Constructor: gọi lớp cha Feedback(info) trước, sau đó khởi tạo 4 thuộc tính riêng
ComicPurchaseFeedback::ComicPurchaseFeedback(const FeedbackInfo& info, int printQuality,
                                             int packaging, int story, bool isCollectorEdition)
    : Feedback(info),                           // Khởi tạo phần dữ liệu chung ở lớp cha
      printQuality_(printQuality),              // Gán điểm chất lượng in (1..5)
      packaging_(packaging),                    // Gán điểm đóng gói (1..5)
      story_(story),                            // Gán điểm nội dung cốt truyện (1..5)
      isCollectorEdition_(isCollectorEdition) { // Gán cờ bản sưu tầm (true/false)
    // Dùng hàm protected validateRating() kế thừa từ lớp cha để kiểm tra cả 3 điểm [1..5]
    validateRating(printQuality_, "Diem chat luong in");
    validateRating(packaging_, "Diem dong goi");
    validateRating(story_, "Diem noi dung truyen");
}

// Trả về tên loại đánh giá (phân biệt rõ giữa bản sưu tầm và bản thường)
string ComicPurchaseFeedback::getType() const {
    return isCollectorEdition_ ? "Comic Purchase (Collector)" : "Comic Purchase Feedback";
}

// [Lesson 5 - Đa hình]: Công thức tính điểm quy đổi riêng cho Mua truyện tranh
double ComicPurchaseFeedback::calculateScore() const {
    double score = 0.0;
    if (isCollectorEdition_) {
        // Bản sưu tầm: khách cực kỳ quan tâm chất lượng in (35%) và đóng gói không móp góc (35%)
        score = 0.35 * printQuality_ + 0.35 * packaging_ + 0.20 * story_ + 0.10 * getRating();
    } else {
        // Bản phổ thông: khách quan tâm nhất đến nội dung cốt truyện (40%)
        score = 0.25 * printQuality_ + 0.20 * packaging_ + 0.40 * story_ + 0.15 * getRating();
    }
    return clampScore(score);  // Kẹp kết quả luôn nằm trong [1.0, 5.0]
}

// Tự đánh giá mức độ nghiêm trọng của sự cố mua truyện
SeverityLevel ComicPurchaseFeedback::evaluateSeverity() const {
    if (isCollectorEdition_ && (printQuality_ <= 2 || packaging_ <= 2)) {
        return SeverityLevel::High;  // Bản sưu tầm mà bị lỗi in hoặc móp góc -> ưu tiên cao (High)
    }
    if (printQuality_ <= 1) return SeverityLevel::High;  // Lỗi in quá nặng (1 sao) -> High
    if (printQuality_ <= 2 || packaging_ <= 2 || getRating() <= 2) {
        return SeverityLevel::Low;   // Điểm thấp nhẹ -> mức Low, cần theo dõi
    }
    return SeverityLevel::Normal;    // Không có sự cố
}

// Gợi ý hướng xử lý cụ thể cho nhân viên bán hàng
string ComicPurchaseFeedback::generateActionPlan() const {
    if (printQuality_ <= 2) return "Lien he doi ban in loi va kiem tra lo truyen hien tai.";
    if (packaging_ <= 2)    return "Nang cap dong goi chong soc va gui voucher xin loi.";
    if (getRating() <= 2)   return "Cham soc khach hang de tim hieu ly do chua hai long.";
    return "Khong can xu ly.";
}

// [Lesson 5 - Đa hình]: Điểm thưởng tích lũy khi đánh giá mua truyện tranh
int ComicPurchaseFeedback::calculateRewardPoints() const {
    int pts = isCollectorEdition_ ? 20 : 10;  // Đánh giá bản sưu tầm thưởng 20đ, bản thường 10đ
    if (!getComment().empty()) pts += 5;      // Có viết bình luận chi tiết -> thưởng thêm +5đ
    return pts;
}

// In dòng thông tin riêng của Mua truyện (được Feedback::display() tự động gọi nhờ đa hình)
void ComicPurchaseFeedback::displayDetails() const {
    cout << "Chi tiet Mua truyen: In=" << printQuality_ << "/5, Dong goi=" << packaging_
         << "/5, Noi dung=" << story_ << "/5 | Phien ban: "
         << (isCollectorEdition_ ? "Suu tam" : "Thuong") << "\n";
}

// Đóng gói 4 thuộc tính riêng thành chuỗi ngăn cách bởi '|' để ghi vào file text
string ComicPurchaseFeedback::serializeDetails() const {
    return to_string(printQuality_) + "|" +         // Cột 10: điểm chất lượng in
           to_string(packaging_) + "|" +            // Cột 11: điểm đóng gói
           to_string(story_) + "|" +                // Cột 12: điểm nội dung
           (isCollectorEdition_ ? "1" : "0");       // Cột 13: 1 = sưu tầm, 0 = thường
}

// --- [feedback\BuybackFeedback.cpp] ---
// ============================================================================
// BuybackFeedback.cpp — Cài đặt chi tiết lớp Đánh giá THU MUA truyện cũ
// ============================================================================



// Constructor: gọi lớp cha Feedback(info) trước, sau đó kiểm tra 4 thuộc tính riêng
BuybackFeedback::BuybackFeedback(const FeedbackInfo& info, const string& itemKind,
                                 int priceFairness, int staffAttitude, bool wouldSellAgain)
    : Feedback(info),                  // Khởi tạo 9 biến chung ở lớp cha Feedback
      itemKind_(itemKind),             // Gán loại hàng bán lại (VD: "Comic Set")
      priceFairness_(priceFairness),   // Gán điểm giá thu mua hợp lý (1..5)
      staffAttitude_(staffAttitude),   // Gán điểm thái độ nhân viên định giá (1..5)
      wouldSellAgain_(wouldSellAgain) {// Gán cờ khách có muốn quay lại bán tiếp không
    if (itemKind_.empty()) {           // Cấm bỏ trống loại hàng thu mua
        throw InvalidFeedbackDataException("Loai hang thu mua khong duoc de trong!");
    }
    validateRating(priceFairness_, "Diem gia thu mua hop ly");
    validateRating(staffAttitude_, "Diem thai do nhan vien");
}

// [Lesson 5 - Đa hình]: Công thức tính điểm riêng cho Thu mua (giá thu mua chiếm 50%)
double BuybackFeedback::calculateScore() const {
    double score = 0.50 * priceFairness_ + 0.30 * staffAttitude_ + 0.20 * getRating();
    return clampScore(score);
}

// Đánh giá mức nghiêm trọng: thái độ nhân viên kém (<= 2) -> High
SeverityLevel BuybackFeedback::evaluateSeverity() const {
    if (staffAttitude_ <= 2) return SeverityLevel::High;
    if ((priceFairness_ <= 2 && !wouldSellAgain_) || getRating() <= 2) return SeverityLevel::Low;
    return SeverityLevel::Normal;
}

// Gợi ý hướng xử lý cho quản lý quầy thu mua
string BuybackFeedback::generateActionPlan() const {
    if (staffAttitude_ <= 2) return "Nhac nho thai do nhan vien quay thu mua va xin loi khach hang.";
    if (priceFairness_ <= 2 && !wouldSellAgain_) return "Ra soat lai bang gia thu mua " + itemKind_ + " cu.";
    return "Khong can xu ly.";
}

// [Lesson 5 - Đa hình]: Điểm thưởng tích lũy khi đánh giá thu mua truyện cũ
int BuybackFeedback::calculateRewardPoints() const {
    int pts = 10;                             // Điểm cơ bản
    if (wouldSellAgain_) pts += 10;           // Khách hài lòng muốn tiếp tục bán truyện -> +10đ
    if (!getComment().empty()) pts += 5;      // Có góp ý chi tiết -> +5đ
    return pts;
}

// In chi tiết riêng của Thu mua truyện cũ
void BuybackFeedback::displayDetails() const {
    cout << "Chi tiet Thu mua (" << itemKind_ << "): Gia hop ly=" << priceFairness_
         << "/5, Thai do NV=" << staffAttitude_ << "/5 | Ban lai lan sau: "
         << (wouldSellAgain_ ? "Co" : "Khong") << "\n";
}

// Đóng gói 4 thuộc tính riêng thành chuỗi lưu file
string BuybackFeedback::serializeDetails() const {
    return escapeField(itemKind_) + "|" +    // Cột 10: loại hàng thu mua
           to_string(priceFairness_) + "|" + // Cột 11: điểm giá hợp lý
           to_string(staffAttitude_) + "|" + // Cột 12: điểm thái độ nhân viên
           (wouldSellAgain_ ? "1" : "0");    // Cột 13: có bán lại lần sau không (1/0)
}

// --- [feedback\RewardSystem.cpp] ---
// ============================================================================
// RewardSystem.cpp — Cài đặt Hệ thống Tích điểm thưởng & Quy đổi Voucher
// ============================================================================



// Không gian tên ẩn danh: chỉ dùng nội bộ bên trong file RewardSystem.cpp
namespace {

// Struct tạm lưu 1 hàng trên bảng xếp hạng điểm thưởng khách hàng
struct CustomerRewardRow {
    string customerName;  // Tên khách hàng
    int reviewCount;      // Số lượng đánh giá khách đã gửi
    int totalPoints;      // Tổng điểm thưởng tích lũy được
};

// Hàm so sánh cho sort(): khách có điểm thưởng cao hơn đứng trước; bằng điểm thì nhiều đánh giá hơn đứng trước
bool compareRewardRow(const CustomerRewardRow& a, const CustomerRewardRow& b) {
    if (a.totalPoints != b.totalPoints) return a.totalPoints > b.totalPoints;
    return a.reviewCount > b.reviewCount;
}

}  // namespace

// Cộng dồn tổng điểm thưởng của 1 khách hàng cụ thể trong danh sách `list`
int RewardSystem::getCustomerTotalPoints(const vector<Feedback*>& list,
                                         const string& customerName) {
    int total = 0;                                       // Biến cộng dồn điểm
    for (size_t i = 0; i < list.size(); ++i) {           // Duyệt từng con trỏ Feedback* trong danh sách
        if (list[i]->getReviewerName() == customerName) {// Nếu đúng tên khách hàng cần tính
            total += list[i]->calculateRewardPoints();   // [Đa hình]: tự gọi đúng công thức thưởng của từng lớp con
        }
    }
    return total;                                        // Trả về tổng điểm
}

// Quy đổi tổng điểm thưởng thành hạng Voucher ưu đãi tương ứng
string RewardSystem::determineVoucherTier(int totalPoints) {
    if (totalPoints >= 100) {  // Mốc >= 100 điểm: hạng VIP cao nhất
        return "VOUCHER VIP: Mien phi 1 ngay thue Board Game / Truyen";
    }
    if (totalPoints >= 60) {   // Mốc 60..99 điểm: hạng Bạc
        return "VOUCHER BAC: Giam 20% + Tang 1 nuoc uong tai quan";
    }
    if (totalPoints >= 30) {   // Mốc 30..59 điểm: hạng Đồng
        return "VOUCHER DONG: Giam 10% don thue/mua tiep theo";
    }
    // Dưới 30 điểm: chưa đủ mốc đổi Voucher
    return "Chua du diem doi Voucher (can toi thieu 30 diem)";
}

// Gom nhóm tất cả khách hàng, tính tổng điểm + Voucher và in bảng xếp hạng điểm thưởng
void RewardSystem::displayCustomerRewards(const vector<Feedback*>& list) {
    if (list.empty()) {  // Danh sách trống thì báo và thoát sớm
        cout << "Chua co danh gia nao de tinh diem thuong.\n";
        return;
    }

    // Dùng map gom nhóm: key = tên khách hàng, value = cặp {số lượt đánh giá, tổng điểm thưởng}
    map<string, pair<int, int>> stats;
    for (size_t i = 0; i < list.size(); ++i) {
        const string name = list[i]->getReviewerName();          // Lấy tên khách hàng
        stats[name].first += 1;                                  // Tăng số lượng đánh giá lên 1
        stats[name].second += list[i]->calculateRewardPoints();  // Cộng dồn điểm thưởng (đa hình!)
    }

    // Đổ kết quả từ map sang vector<CustomerRewardRow> để dùng sort() sắp xếp theo điểm
    vector<CustomerRewardRow> rows;
    for (map<string, pair<int, int>>::const_iterator it = stats.begin();
         it != stats.end(); ++it) {
        CustomerRewardRow row;
        row.customerName = it->first;        // Tên khách hàng
        row.reviewCount = it->second.first;  // Số bài đánh giá
        row.totalPoints = it->second.second; // Tổng điểm thưởng
        rows.push_back(row);                 // Đưa hàng vào mảng rows
    }

    // Sắp xếp danh sách khách hàng theo tổng điểm giảm dần
    sort(rows.begin(), rows.end(), compareRewardRow);

    // In bảng kết quả kèm hạng Voucher quy đổi của từng khách
    cout << "=============== BANG TICH DIEM THUONG & DOI VOUCHER ===============\n";
    for (size_t i = 0; i < rows.size(); ++i) {
        cout << "  " << (i + 1) << ". " << rows[i].customerName
             << " | " << rows[i].totalPoints << " diem (" << rows[i].reviewCount << " danh gia)\n"
             << "     -> Uu dai: " << determineVoucherTier(rows[i].totalPoints) << "\n";
    }
    cout << "===================================================================\n";
}

// --- [feedback\FeedbackManager.cpp] ---
// ============================================================================
// FeedbackManager.cpp — Cài đặt chi tiết lớp quản lý đa hình FeedbackManager
// ============================================================================

// Nhúng đầy đủ 8 lớp con tại cửa hàng để hàm loadFromFile() dựng lại đúng đối tượng từ nhãn tag



// Không gian tên ẩn danh: chứa các hàm trợ giúp nội bộ chỉ dùng trong FeedbackManager.cpp
namespace {

// Đổi toàn bộ chuỗi sang chữ thường (VD: "Catan" -> "catan") để tìm kiếm không phân biệt HOA/thường
string toLowerStr(const string& text) {
    string res = text;
    for (size_t i = 0; i < res.size(); ++i) {
        res[i] = static_cast<char>(tolower(static_cast<unsigned char>(res[i])));
    }
    return res;
}

// Kiểm tra bình luận có chứa từ khóa spam / nhạy cảm bị cấm hay không
bool containsSpamKeyword(const string& comment) {
    if (comment.empty()) return false;                      // Bình luận rỗng -> không phải spam
    string lower = toLowerStr(comment);                     // Đổi về chữ thường để dò không phân biệt hoa/thường
    const string banned[] = {"spam", "lua dao", "rac ruoi", "quang cao", "hack"}; // Danh sách từ khóa cấm
    const size_t count = sizeof(banned) / sizeof(banned[0]);// Tính số lượng từ cấm trong mảng
    for (size_t i = 0; i < count; ++i) {                    // Dò lần lượt từng từ cấm
        if (lower.find(banned[i]) != string::npos) {        // Nếu phát hiện có chứa từ cấm
            return true;                                    // -> Đánh dấu nghi spam
        }
    }
    return false;                                           // Bình luận sạch
}

// Bọc 1 ô văn bản theo chuẩn CSV (đặt trong cặp ngoặc kép "") để mở trên Excel không bị vỡ cột
string escapeCSV(const string& field) {
    string out = "\"";
    for (size_t i = 0; i < field.size(); ++i) {
        if (field[i] == '"') {
            out += "\"\"";       // Quy ước CSV: dấu " bên trong chuỗi phải nhân đôi thành ""
        } else if (field[i] == '\n' || field[i] == '\r') {
            out.push_back(' ');  // Đổi ký tự xuống dòng thành khoảng trắng để nằm gọn trên 1 hàng Excel
        } else {
            out.push_back(field[i]);
        }
    }
    out += "\"";
    return out;
}

// Tách 1 dòng đọc từ file .txt thành danh sách các cột dựa theo dấu '|' (giải mã các ký tự `\|`, `\\`, `\n`)
vector<string> splitEscaped(const string& line) {
    vector<string> fields;  // Mảng chứa từng cột sau khi tách
    string current;         // Bộ đệm lưu nội dung cột đang đọc
    bool escaping = false;  // Cờ báo hiệu ký tự ngay trước đó là dấu thoát '\'

    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (escaping) {                      // Nếu đang ở chế độ giải mã ký tự sau '\'
            if (c == 'n') {
                current.push_back('\n');     // "\n" -> khôi phục ký tự xuống dòng thật
            } else {
                current.push_back(c);        // "\|" hoặc "\\" -> khôi phục '|' hoặc '\'
            }
            escaping = false;                // Tắt cờ thoát
        } else if (c == '\\') {
            escaping = true;                 // Gặp '\' -> bật cờ chờ ký tự kế tiếp
        } else if (c == '|') {
            fields.push_back(current);       // Gặp '|' -> kết thúc cột hiện tại
            current.clear();                 // Xóa bộ đệm để bắt đầu cột mới
        } else {
            current.push_back(c);            // Ký tự bình thường -> nối tiếp vào cột
        }
    }
    if (escaping) {
        current.push_back('\\');             // Phòng hờ nếu dấu '\' nằm ở cuối dòng
    }
    fields.push_back(current);               // Lưu cột cuối cùng trên dòng
    return fields;
}

// Chuyển chuỗi chữ sang số nguyên an toàn (không bị crash chương trình; trả kết quả qua biến `ok`)
int parseIntSafe(const string& text, bool& ok) {
    ok = false;
    if (text.empty()) return 0;

    size_t start = 0;
    int sign = 1;
    if (text[0] == '-') {                    // Hỗ trợ đọc số âm (nếu có)
        sign = -1;
        start = 1;
        if (text.size() == 1) return 0;      // Chỉ có mỗi dấu '-' -> sai
    }

    int value = 0;
    for (size_t i = start; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9') return 0; // Gặp ký tự không phải chữ số -> báo lỗi
        value = value * 10 + (text[i] - '0');         // Ghép chữ số vào hàng đơn vị
    }
    ok = true;                               // Đọc thành công
    return value * sign;
}

// Chuyển chuỗi "1" -> true, "0" -> false an toàn (nếu gặp chữ lạ thì đặt ok = false)
bool parseBoolSafe(const string& text, bool& ok) {
    if (text == "1") { ok = true; return true; }
    if (text == "0") { ok = true; return false; }
    ok = false;
    return false;
}

// Struct tạm lưu 1 hàng trên bảng xếp hạng sản phẩm / chi nhánh
struct RankRow {
    string targetName;  // Tên cuốn truyện / bộ Board Game / chi nhánh
    double avgScore;    // Điểm quy đổi trung bình
    int reviewCount;    // Tổng số bài đánh giá của sản phẩm đó
};

// Hàm so sánh cho sort(): điểm trung bình cao hơn xếp trước; bằng điểm thì nhiều đánh giá hơn xếp trước
bool compareRankRow(const RankRow& a, const RankRow& b) {
    if (a.avgScore != b.avgScore) return a.avgScore > b.avgScore;
    return a.reviewCount > b.reviewCount;
}

// Hàm so sánh cho sort(): nhiều vote hữu ích hơn xếp trước; bằng nhau thì điểm quy đổi cao hơn xếp trước
bool compareHelpful(const Feedback* a, const Feedback* b) {
    if (a->getHelpfulVotes() != b->getHelpfulVotes()) {
        return a->getHelpfulVotes() > b->getHelpfulVotes();
    }
    return a->calculateScore() > b->calculateScore();
}

}  // namespace

// ============================================================================
// LUẬT BỘ BA (Rule of Three — Lesson 3 Slide 13 + Lesson 5 Đa hình clone())
// Đảm bảo khi sao chép (Copy) hoặc gán (=) đối tượng FeedbackManager, hai đối tượng
// KHÔNG dùng chung địa chỉ con trỏ (tránh lỗi Double Free khi hủy!)
// ============================================================================

// 1. Copy Constructor: tạo bản sao độc lập (Deep Copy) cho cả list_ và trash_
FeedbackManager::FeedbackManager(const FeedbackManager& other) {
    for (size_t i = 0; i < other.list_.size(); ++i) {
        list_.push_back(other.list_[i]->clone());   // Gọi hàm ảo clone() -> tạo đúng bản sao lớp con
    }
    for (size_t i = 0; i < other.trash_.size(); ++i) {
        trash_.push_back(other.trash_[i]->clone()); // Sao chép sâu cả các mục trong thùng rác
    }
}

// 2. Toán tử gán (=): dọn dẹp bộ nhớ cũ rồi mới sao chép sâu từ `other`
FeedbackManager& FeedbackManager::operator=(const FeedbackManager& other) {
    if (this == &other) {  // Chống tự gán (VD: m = m) kẻo tự xóa mất dữ liệu của chính mình
        return *this;
    }

    // Bước 1: Giải phóng toàn bộ đối tượng cũ đang giữ ở list_ và trash_
    for (size_t i = 0; i < list_.size(); ++i) {
        delete list_[i];
    }
    list_.clear();
    for (size_t i = 0; i < trash_.size(); ++i) {
        delete trash_[i];
    }
    trash_.clear();

    // Bước 2: Nhân bản sâu toàn bộ phần tử từ `other` sang vùng nhớ mới độc lập
    for (size_t i = 0; i < other.list_.size(); ++i) {
        list_.push_back(other.list_[i]->clone());
    }
    for (size_t i = 0; i < other.trash_.size(); ++i) {
        trash_.push_back(other.trash_[i]->clone());
    }
    return *this;  // Trả về tham chiếu *this để hỗ trợ gán liên tiếp (a = b = c)
}

// 3. Destructor: tự động chạy khi FeedbackManager kết thúc -> giải phóng 100% bộ nhớ Heap
FeedbackManager::~FeedbackManager() {
    for (size_t i = 0; i < list_.size(); ++i) {
        delete list_[i];   // Gọi destructor ảo ~Feedback() -> hủy đúng lớp con
    }
    list_.clear();
    for (size_t i = 0; i < trash_.size(); ++i) {
        delete trash_[i];  // Dọn nốt các con trỏ nằm trong thùng rác để không rò rỉ bộ nhớ
    }
    trash_.clear();
}

// ============================================================================
// NHÓM 1: CRUD & THÙNG RÁC HOÀN TÁC XÓA (UNDO DELETE)
// ============================================================================

// Thêm 1 đánh giá mới (đã tạo bằng `new`) vào danh sách quản lý
bool FeedbackManager::addFeedback(Feedback* fb) {
    if (fb == nullptr) {                          // Không nhận con trỏ rỗng
        return false;
    }
    // Kiểm tra trùng mã ID -> nếu đã tồn tại thì giải phóng `fb` (tránh leak RAM) rồi ném ngoại lệ
    if (findById(fb->getId()) != nullptr) {
        string dupId = fb->getId();               // Lưu lại ID trước khi delete fb
        delete fb;                                // Giải phóng vùng nhớ thừa ngay lập tức
        throw DuplicateFeedbackException(dupId);  // Ném ngoại lệ trùng mã ID
    }

    // [Lesson 5 - Đa hình]: Gọi hàm ảo evaluateSeverity() -> tự chạy đúng luật của lớp con
    if (fb->evaluateSeverity() >= SeverityLevel::High) {
        fb->escalate();  // Mức High hoặc Critical -> tự động gắn cờ xử lý gấp
    } else {
        fb->approve();   // Mức Normal hoặc Low -> tự động duyệt công khai
    }

    list_.push_back(fb); // Lưu con trỏ vào danh sách chính
    return true;
}

// Tìm bài đánh giá theo mã ID (duyệt tuyến tính; không tìm thấy trả về nullptr)
Feedback* FeedbackManager::findById(const string& id) const {
    for (size_t i = 0; i < list_.size(); ++i) {
        if (list_[i]->getId() == id) {
            return list_[i];
        }
    }
    return nullptr;
}

// Xóa mềm theo mã ID: chuyển con trỏ từ `list_` sang thùng rác `trash_` để có thể Hoàn tác (Undo)
bool FeedbackManager::removeFeedback(const string& id) {
    for (size_t i = 0; i < list_.size(); ++i) {
        if (list_[i]->getId() == id) {
            trash_.push_back(list_[i]);  // Giữ lại con trỏ trong thùng rác (chưa delete vội)
            list_.erase(list_.begin() + static_cast<ptrdiff_t>(i)); // Gỡ khỏi danh sách chính
            return true;
        }
    }
    return false;  // Không tìm thấy mã ID cần xóa
}

// Hoàn tác thao tác xóa gần nhất (lấy phần tử cuối cùng trong thùng rác `trash_` khôi phục về `list_`)
bool FeedbackManager::undoLastDelete() {
    if (trash_.empty()) {                // Thùng rác trống -> không có gì để khôi phục
        return false;
    }
    Feedback* restored = trash_.back();  // Lấy đánh giá vừa xóa sau cùng (kiểu ngăn xếp LIFO)
    trash_.pop_back();                   // Rút khỏi thùng rác

    // Phòng trường hợp sau khi xóa, người dùng đã tạo 1 bài khác trùng mã ID với bài sắp khôi phục
    if (findById(restored->getId()) != nullptr) {
        trash_.push_back(restored);      // Đặt trả lại vào thùng rác để không mất con trỏ
        throw DuplicateFeedbackException(restored->getId());
    }

    list_.push_back(restored);           // Đưa trở lại danh sách chính thành công
    return true;
}

// Dọn sạch thùng rác: xóa vĩnh viễn và giải phóng RAM thật sự bằng lệnh `delete`
int FeedbackManager::emptyTrash() {
    int removed = static_cast<int>(trash_.size()); // Đếm số mục sắp xóa vĩnh viễn
    for (size_t i = 0; i < trash_.size(); ++i) {
        delete trash_[i];                          // Giải phóng bộ nhớ từng đối tượng
    }
    trash_.clear();                                // Làm rỗng vector thùng rác
    return removed;                                // Trả về số lượng đã dọn sạch
}

// Đóng sự cố của bài đánh giá theo mã ID kèm ghi chú kết quả xử lý
bool FeedbackManager::resolveFeedback(const string& id, const string& note) {
    Feedback* fb = findById(id);
    if (fb == nullptr) {
        return false;             // Không tìm thấy mã ID
    }
    return fb->resolve(note);     // Ủy quyền cho hàm resolve() của đối tượng Feedback
}

// ============================================================================
// NHÓM 2: TÌM KIẾM, LỌC & PHÁT HIỆN ĐÁNH GIÁ BẤT THƯỜNG / CHỐNG SPAM
// ============================================================================

// Tìm kiếm gần đúng theo tên sản phẩm / chi nhánh (không phân biệt chữ HOA/thường) + tính điểm TB riêng
void FeedbackManager::displayByTarget(const string& keyword) const {
    string keyLower = toLowerStr(keyword);
    int count = 0;
    double scoreSum = 0.0;

    for (size_t i = 0; i < list_.size(); ++i) {
        string targetLower = toLowerStr(list_[i]->getTargetName());
        if (targetLower.find(keyLower) != string::npos) { // Nếu tên mục tiêu có chứa từ khóa
            list_[i]->display();                          // Gọi hàm display() in thông tin đánh giá
            cout << "-------------------------------------------------------------\n";
            scoreSum += list_[i]->calculateScore();       // Cộng dồn điểm quy đổi (đa hình)
            ++count;
        }
    }

    if (count == 0) {
        cout << "Khong tim thay danh gia nao cho tu khoa: \"" << keyword << "\".\n";
    } else {
        ios::fmtflags oldFlags = cout.flags();
        streamsize oldPrec = cout.precision();
        cout << "=> Tim thay " << count << " danh gia | Diem trung binh nhom nay: "
             << fixed << setprecision(2) << (scoreSum / count) << "/5.00\n";
        cout.flags(oldFlags);
        cout.precision(oldPrec);
    }
}

// Lọc danh sách theo nhãn loại (VD: "COMIC_PURCHASE", "BG_RENTAL", "MEMBERSHIP", "CAFE_DRINK", "SUPPORT"...)
void FeedbackManager::displayByTag(const string& tag) const {
    int count = 0;
    for (size_t i = 0; i < list_.size(); ++i) {
        if (list_[i]->getCategoryTag() == tag) {
            list_[i]->display();
            cout << "-------------------------------------------------------------\n";
            ++count;
        }
    }
    if (count == 0) {
        cout << "Khong co danh gia nao thuoc nhom [" << tag << "].\n";
    }
}

// Lọc các đánh giá có điểm quy đổi thấp (<= maxScore, mặc định 2.5/5.00)
void FeedbackManager::displayLowRated(double maxScore) const {
    int count = 0;
    for (size_t i = 0; i < list_.size(); ++i) {
        if (list_[i]->calculateScore() <= maxScore) {
            list_[i]->display();
            cout << "-------------------------------------------------------------\n";
            ++count;
        }
    }
    if (count == 0) {
        cout << "Khong co danh gia nao co diem <= " << maxScore << "!\n";
    }
}

// Phát hiện đánh giá bất thường / nghi spam theo 2 tiêu chí:
//   1. Lệch điểm quá lớn: |sao gốc - điểm quy đổi| >= 2.0 (VD: bấm nhầm 1 sao nhưng các tiêu chí con toàn 5!)
//   2. Bình luận chứa từ khóa spam / nhạy cảm trong danh sách cấm
void FeedbackManager::displaySuspiciousFeedbacks() const {
    int count = 0;
    ios::fmtflags oldFlags = cout.flags();
    streamsize oldPrec = cout.precision();

    cout << "=========== CANH BAO DANH GIA BAT THUONG / NGHI SPAM ===========\n";
    for (size_t i = 0; i < list_.size(); ++i) {
        const Feedback* fb = list_[i];
        // Tính độ chênh lệch tuyệt đối giữa sao gốc và điểm quy đổi (đa hình)
        double diff = fabs(static_cast<double>(fb->getRating()) - fb->calculateScore());
        bool isScoreMismatch = (diff >= 2.0);               // Cờ báo lệch điểm >= 2.0
        bool isSpamText = containsSpamKeyword(fb->getComment()); // Cờ báo có từ khóa spam

        if (isScoreMismatch || isSpamText) {                // Vi phạm ít nhất 1 trong 2 điều kiện
            ++count;
            cout << count << ". #" << fb->getId() << " [" << fb->getType() << "] - "
                 << fb->getReviewerName() << " (" << fb->getTargetName() << ")\n";
            if (isScoreMismatch) {
                cout << "   -> [LECH DIEM] Sao goc=" << fb->getRating()
                     << "/5 nhung diem quy doi=" << fixed << setprecision(2)
                     << fb->calculateScore() << "/5.00 (lech " << diff << " diem)\n";
            }
            if (isSpamText) {
                cout << "   -> [NGHI SPAM] Binh luan chua tu khoa nhay cam: \""
                     << fb->getComment() << "\"\n";
            }
        }
    }

    if (count == 0) {
        cout << "  Khong phat hien danh gia bat thuong hay spam nao!\n";
    }
    cout << "================================================================\n";

    cout.flags(oldFlags);
    cout.precision(oldPrec);
}

// ============================================================================
// NHÓM 3: THỐNG KÊ, BIỂU ĐỒ PHÂN BỐ SAO & BẢNG ĐIỂM THƯỞNG VOUCHER
// ============================================================================

// Tính điểm quy đổi trung bình của toàn bộ danh sách đánh giá
double FeedbackManager::calculateAverageScore() const {
    if (list_.empty()) return 0.0;                  // Tránh chia cho 0 khi danh sách rỗng
    double sum = 0.0;
    for (size_t i = 0; i < list_.size(); ++i) {
        sum += list_[i]->calculateScore();          // [Lesson 5 - Đa hình]
    }
    return sum / static_cast<double>(list_.size()); // Trả về trung bình cộng
}

// In toàn bộ các đánh giá đang có trong hệ thống
void FeedbackManager::displayAll() const {
    if (list_.empty()) {
        cout << "Chua co danh gia nao trong he thong.\n";
        return;
    }
    for (size_t i = 0; i < list_.size(); ++i) {
        list_[i]->display();  // Gọi hàm display() in chi tiết đánh giá
        cout << "-------------------------------------------------------------\n";
    }
}

// Lọc và in tất cả các sự cố chưa giải quyết có mức độ >= High kèm hướng xử lý đề xuất
void FeedbackManager::displayUrgentIssues() const {
    int count = 0;
    for (size_t i = 0; i < list_.size(); ++i) {
        const Feedback* fb = list_[i];
        if (fb->getStatus() != FeedbackStatus::Resolved &&
            fb->evaluateSeverity() >= SeverityLevel::High) {
            ++count;
            cout << count << ". #" << fb->getId()
                 << " [" << severityToString(fb->evaluateSeverity()) << "] "
                 << fb->getType() << " - " << fb->getTargetName() << "\n"
                 << "   -> Huong xu ly: " << fb->generateActionPlan() << "\n";
        }
    }
    if (count == 0) {
        cout << "Khong co su co nao can xu ly gap!\n";
    }
}

// Gom nhóm theo tên sản phẩm / chi nhánh, tính điểm trung bình và xếp hạng từ cao -> thấp
void FeedbackManager::displayTargetRanking() const {
    if (list_.empty()) {
        cout << "Chua co du lieu de xep hang.\n";
        return;
    }

    // map: key = tên sản phẩm/chi nhánh, value = {tổng điểm quy đổi, số lượt đánh giá}
    map<string, pair<double, int>> stats;
    for (size_t i = 0; i < list_.size(); ++i) {
        const string name = list_[i]->getTargetName();
        stats[name].first += list_[i]->calculateScore();
        stats[name].second += 1;
    }

    // Chuyển từ map sang vector<RankRow> để sắp xếp
    vector<RankRow> rows;
    for (map<string, pair<double, int>>::const_iterator it = stats.begin();
         it != stats.end(); ++it) {
        RankRow r;
        r.targetName = it->first;
        r.reviewCount = it->second.second;
        r.avgScore = it->second.first / static_cast<double>(r.reviewCount);
        rows.push_back(r);
    }

    // Sắp xếp giảm dần theo điểm trung bình (STL sort)
    sort(rows.begin(), rows.end(), compareRankRow);

    ios::fmtflags oldFlags = cout.flags();
    streamsize oldPrec = cout.precision();

    cout << "=============== BANG XEP HANG SAN PHAM / CHI NHANH ===============\n";
    for (size_t i = 0; i < rows.size(); ++i) {
        cout << "  " << (i + 1) << ". " << rows[i].targetName
             << " | Diem TB: " << fixed << setprecision(2) << rows[i].avgScore << "/5.00"
             << " (" << rows[i].reviewCount << " danh gia)\n";
    }
    cout << "==================================================================\n";

    cout.flags(oldFlags);
    cout.precision(oldPrec);
}

// In Top N bài đánh giá nhận được nhiều lượt bình chọn "Hữu ích" nhất
void FeedbackManager::displayTopHelpful(size_t topN) const {
    if (list_.empty()) {
        cout << "Chua co danh gia nao.\n";
        return;
    }

    vector<const Feedback*> sorted;  // Mảng con trỏ tạm để sắp xếp mà không làm xáo trộn list_ gốc
    for (size_t i = 0; i < list_.size(); ++i) {
        sorted.push_back(list_[i]);
    }

    sort(sorted.begin(), sorted.end(), compareHelpful);
    if (sorted.size() > topN) {
        sorted.resize(topN);         // Chỉ giữ lại tối đa topN phần tử đầu
    }

    ios::fmtflags oldFlags = cout.flags();
    streamsize oldPrec = cout.precision();

    cout << "=============== TOP " << sorted.size() << " DANH GIA HUU ICH NHAT ===============\n";
    for (size_t i = 0; i < sorted.size(); ++i) {
        cout << "  " << (i + 1) << ". #" << sorted[i]->getId()
             << " [" << sorted[i]->getType() << "] " << sorted[i]->getTargetName()
             << " - " << sorted[i]->getReviewerName()
             << " (" << sorted[i]->getHelpfulVotes() << " votes | "
             << fixed << setprecision(2) << sorted[i]->calculateScore() << "/5.00)\n";
    }
    cout << "==============================================================\n";

    cout.flags(oldFlags);
    cout.precision(oldPrec);
}

// Vẽ biểu đồ cột ngang phân bố số sao gốc (từ 5 sao xuống 1 sao) ngay trên màn hình console
void FeedbackManager::displayStarDistribution() const {
    int counts[6] = {0, 0, 0, 0, 0, 0};  // Mảng đếm số lượng đánh giá ứng với từng mức 1..5 sao
    for (size_t i = 0; i < list_.size(); ++i) {
        int r = list_[i]->getRating();   // Lấy số sao gốc (1..5)
        if (r >= 1 && r <= 5) {
            counts[r]++;                 // Tăng bộ đếm tương ứng với số sao đó
        }
    }

    cout << "--- BIEU DO PHAN BO SAO (1* -> 5*) ---\n";
    for (int star = 5; star >= 1; --star) {      // In từ 5 sao giảm dần xuống 1 sao
        cout << "  " << star << " sao | ";
        for (int k = 0; k < counts[star]; ++k) {
            cout << "###";                       // Mỗi đánh giá vẽ 1 khối cột "###"
        }
        cout << " (" << counts[star] << ")\n";   // In con số cụ thể ở cuối thanh
    }
}

// In bảng báo cáo thống kê tổng quan cửa hàng (kèm số mục thùng rác, tổng điểm thưởng & biểu đồ sao)
void FeedbackManager::displaySummaryReport() const {
    int urgentOpen = 0;     // Đếm số sự cố mức High/Critical chưa đóng
    int resolvedCount = 0;  // Đếm số sự cố đã giải quyết xong
    int totalVotes = 0;     // Tổng số lượt bình chọn hữu ích
    int totalRewards = 0;   // Tổng số điểm thưởng đã cấp cho khách

    for (size_t i = 0; i < list_.size(); ++i) {
        totalVotes += list_[i]->getHelpfulVotes();
        totalRewards += list_[i]->calculateRewardPoints(); // [Đa hình]
        if (list_[i]->getStatus() == FeedbackStatus::Resolved) {
            ++resolvedCount;
        } else if (list_[i]->evaluateSeverity() >= SeverityLevel::High) {
            ++urgentOpen;
        }
    }

    ios::fmtflags oldFlags = cout.flags();
    streamsize oldPrec = cout.precision();

    cout << "================== BAO CAO TONG QUAN DANH GIA ==================\n";
    cout << "Tong so danh gia      : " << list_.size() << " (Thung rac: " << trash_.size() << ")\n";
    cout << "Su co can xu ly gap   : " << urgentOpen << "\n";
    cout << "Su co da giai quyet   : " << resolvedCount << "\n";
    cout << "Tong luot binh chon   : " << totalVotes << " vote(s)\n";
    cout << "Tong diem thuong cap  : " << totalRewards << " diem\n";
    cout << "Diem trung binh chung : " << fixed << setprecision(2)
         << calculateAverageScore() << "/5.00\n";
    displayStarDistribution();  // Gọi vẽ biểu đồ phân bố sao ngay bên dưới
    cout << "================================================================\n";

    cout.flags(oldFlags);
    cout.precision(oldPrec);
}

// Ủy quyền cho lớp hỗ trợ RewardSystem hiển thị bảng tích điểm & quy đổi Voucher
void FeedbackManager::displayRewardBoard() const {
    RewardSystem::displayCustomerRewards(list_);
}

// ============================================================================
// NHÓM 4: LƯU / ĐỌC FILE VĂN BẢN (.TXT) & XUẤT EXCEL (.CSV)
// ============================================================================

// Lưu toàn bộ danh sách đánh giá xuống file văn bản (mỗi đánh giá = 1 dòng)
bool FeedbackManager::saveToFile(const string& filePath) const {
    ofstream out(filePath);  // Mở luồng ghi file
    if (!out.is_open()) {
        return false;        // Không mở được file (sai đường dẫn hoặc thiếu quyền ghi)
    }
    for (size_t i = 0; i < list_.size(); ++i) {
        out << list_[i]->serialize() << "\n";  // Gọi hàm serialize() đóng gói thành 1 dòng
    }
    return true;
}

// Đọc lại dữ liệu từ file văn bản, nhận diện nhãn tag và `new` đúng từng lớp con trong 8 lớp
int FeedbackManager::loadFromFile(const string& filePath) {
    ifstream in(filePath);   // Mở luồng đọc file
    if (!in.is_open()) {
        return -1;           // Báo lỗi không tìm thấy hoặc không mở được file
    }

    int loadedCount = 0;     // Đếm số bản ghi đọc thành công
    string line;
    while (getline(in, line)) {                          // Đọc từng dòng trong file
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line.erase(line.size() - 1);                 // Xóa ký tự '\r' thừa trên Windows
        }
        if (line.empty()) continue;                      // Bỏ qua dòng trống

        vector<string> f = splitEscaped(line);           // Tách dòng thành các cột dựa theo dấu '|'
        if (f.size() < 11) continue;                     // Dòng bị hỏng, thiếu cột cơ bản -> bỏ qua

        // Đọc 3 cột số chung: sao gốc (cột 4), mã trạng thái (cột 6), lượt vote (cột 7)
        bool ok1 = false, ok2 = false, ok3 = false;
        int rating = parseIntSafe(f[4], ok1);
        int statusCode = parseIntSafe(f[6], ok2);
        int helpfulVotes = parseIntSafe(f[7], ok3);
        if (!ok1 || !ok2 || !ok3 || statusCode < 0 || statusCode > 3) continue;

        FeedbackInfo info{f[1], f[2], f[3], rating, f[5]};       // Dựng lại struct thông tin chung
        FeedbackStatus status = static_cast<FeedbackStatus>(statusCode);
        const string& storeReply = f[8];
        const string& resNote = f[9];
        const string& tag = f[0];                                // Cột 0: nhãn nhận diện loại lớp con

        // [Lesson 6 - try/catch]: Bọc quá trình `new` trong try-catch để nếu dữ liệu trong file
        // bị sửa sai (VD: sao = 99) thì chỉ bỏ qua dòng lỗi đó, chương trình KHÔNG bị sập!
        Feedback* fb = nullptr;
        try {
            if (tag == "COMIC_PURCHASE" && f.size() == 14) {
                bool a = false, b = false, c = false, d = false;
                int p = parseIntSafe(f[10], a);
                int pk = parseIntSafe(f[11], b);
                int st = parseIntSafe(f[12], c);
                bool col = parseBoolSafe(f[13], d);
                if (a && b && c && d) {
                    fb = new ComicPurchaseFeedback(info, p, pk, st, col);
                }
            } else if (tag == "COMIC_RENTAL" && f.size() == 15) {
                bool a = false, b = false, c = false, d = false;
                int days = parseIntSafe(f[10], a);
                bool en = parseBoolSafe(f[11], b);
                int cond = parseIntSafe(f[12], c);
                bool dmg = parseBoolSafe(f[13], d);
                if (a && b && c && d) {
                    fb = new ComicRentalFeedback(info, days, en, cond, dmg, f[14]);
                }
            } else if (tag == "BG_RENTAL" && f.size() == 15) {
                bool a = false, b = false, c = false, d = false;
                int days = parseIntSafe(f[10], a);
                bool en = parseBoolSafe(f[11], b);
                int comp = parseIntSafe(f[12], c);
                int rule = parseIntSafe(f[13], d);
                if (a && b && c && d) {
                    fb = new BoardGameRentalFeedback(info, days, en, comp, rule, f[14]);
                }
            } else if (tag == "BUYBACK" && f.size() == 14) {
                bool a = false, b = false, c = false;
                int price = parseIntSafe(f[11], a);
                int staff = parseIntSafe(f[12], b);
                bool again = parseBoolSafe(f[13], c);
                if (a && b && c) {
                    fb = new BuybackFeedback(info, f[10], price, staff, again);
                }
            } else if (tag == "TABLE_SESSION" && f.size() == 14) {
                bool a = false, b = false, c = false;
                int gm = parseIntSafe(f[11], a);
                int amb = parseIntSafe(f[12], b);
                int wait = parseIntSafe(f[13], c);
                if (a && b && c) {
                    fb = new TableSessionFeedback(info, f[10], gm, amb, wait);
                }
            } else if (tag == "MEMBERSHIP" && f.size() == 15) {
                bool a = false, b = false, c = false, d = false;
                int staff = parseIntSafe(f[10], a);
                int wait = parseIntSafe(f[11], b);
                int benefit = parseIntSafe(f[13], c);
                bool renew = parseBoolSafe(f[14], d);
                if (a && b && c && d) {
                    fb = new MembershipFeedback(info, staff, wait, f[12], benefit, renew);
                }
            } else if (tag == "CAFE_DRINK" && f.size() == 15) {
                bool a = false, b = false, c = false, d = false;
                int staff = parseIntSafe(f[10], a);
                int wait = parseIntSafe(f[11], b);
                int taste = parseIntSafe(f[13], c);
                int priceVal = parseIntSafe(f[14], d);
                if (a && b && c && d) {
                    fb = new CafeDrinkFeedback(info, staff, wait, f[12], taste, priceVal);
                }
            } else if (tag == "SUPPORT" && f.size() == 15) {
                bool a = false, b = false, c = false, d = false;
                int staff = parseIntSafe(f[10], a);
                int wait = parseIntSafe(f[11], b);
                int fair = parseIntSafe(f[13], c);
                bool resolved = parseBoolSafe(f[14], d);
                if (a && b && c && d) {
                    fb = new SupportFeedback(info, staff, wait, f[12], fair, resolved);
                }
            }
        } catch (const exception&) {
            delete fb;     // Nếu gặp ngoại lệ lúc khởi tạo -> dọn con trỏ và bỏ qua dòng lỗi
            fb = nullptr;
        }

        // Nếu tạo đối tượng thành công và mã ID chưa có trong danh sách thì khôi phục trạng thái rồi lưu vào
        if (fb != nullptr) {
            if (findById(fb->getId()) == nullptr) {
                fb->restoreState(status, helpfulVotes, storeReply, resNote);
                list_.push_back(fb);
                ++loadedCount;
            } else {
                delete fb; // Bị trùng ID -> hủy con trỏ thừa để không rò rỉ bộ nhớ
            }
        }
    }
    return loadedCount;    // Trả về tổng số đánh giá đã nạp thành công
}

// Xuất toàn bộ danh sách đánh giá ra file .csv (mở trực tiếp bằng Microsoft Excel)
bool FeedbackManager::exportToCSV(const string& filePath) const {
    ofstream out(filePath);
    if (!out.is_open()) {
        return false;
    }

    // Ghi 3 byte UTF-8 BOM ở đầu file để Microsoft Excel tự nhận đúng bảng mã UTF-8
    out << "\xEF\xBB\xBF";
    // Ghi dòng tiêu đề 12 cột của bảng Excel (bao gồm cả cột RewardPoints)
    out << "ID,Type,Target,Reviewer,BaseRating,WeightedScore,Status,Severity,HelpfulVotes,RewardPoints,Comment,ActionPlan\n";
    out << fixed << setprecision(2);

    // Duyệt từng đối tượng trong danh sách và ghi thành từng dòng bảng CSV
    for (size_t i = 0; i < list_.size(); ++i) {
        const Feedback& fb = *list_[i];
        out << escapeCSV(fb.getId()) << ","
            << escapeCSV(fb.getType()) << ","
            << escapeCSV(fb.getTargetName()) << ","
            << escapeCSV(fb.getReviewerName()) << ","
            << fb.getRating() << ","
            << fb.calculateScore() << ","
            << escapeCSV(statusToString(fb.getStatus())) << ","
            << escapeCSV(severityToString(fb.evaluateSeverity())) << ","
            << fb.getHelpfulVotes() << ","
            << fb.calculateRewardPoints() << ","
            << escapeCSV(fb.getComment()) << ","
            << escapeCSV(fb.generateActionPlan()) << "\n";
    }
    return true;
}

// ============================================================================
// PHẦN 5: PHÂN HỆ TÍNH PHÍ & THANH TOÁN (payment_calculator)
// ============================================================================

// --- [payment_calculator\FeeCalculator.h] ---
enum DamageLevel {
    NO_DAMAGE = 0,
    MINOR_DAMAGE = 1,
    MAJOR_DAMAGE = 2
};

class FeeCalculator {
private:
    double vatRate;

protected:
    // Ham ho tro noi bo cho cac lop con tai su dung (dam bao gia tri >= 0)
    double clampNonNegative(double value) const;

public:
    FeeCalculator(double rate = 0.08);
    virtual ~FeeCalculator() = default;

    double getVATRate() const;
    void setVATRate(double rate);

    double calculateSubtotal(double rentalFee, double lateFee, double damageFee) const;
    double calculateLateFee(int lateDays, double lateFeePerDay) const;
    double calculateVAT(double subtotal) const;
    double calculateFinalPayable(double subtotal) const;
    double calculateRefundAmount(double paidAmount, double deduction) const;
};

// --- [payment_calculator\ComicBookFeeCalculator.h] ---
class ComicBookFeeCalculator : public FeeCalculator {
protected:
    double rentalPricePerMonth;
    double lateFeePerDay;
    double damageFeeMinor;
    double damageFeeMajor;

public:
    ComicBookFeeCalculator(double pricePerMonth = 0, double lateFee = 0,
        double minorFee = 0, double majorFee = 0, double vat = 0.08);

    double getRentalPricePerMonth() const;
    double getLateFeePerDay() const;
    double getDamageFeeMinor() const;
    double getDamageFeeMajor() const;

    void setRentalPricePerMonth(double price);
    void setLateFeePerDay(double fee);
    void setDamageFeeMinor(double fee);
    void setDamageFeeMajor(double fee);
};

// --- [payment_calculator\ComicRentalFeeCalculator.h] ---
class ComicRentalFeeCalculator : public ComicBookFeeCalculator {
private:
    int rentalMonths;

public:
    ComicRentalFeeCalculator(double pricePerMonth = 0, double lateFee = 0,
        double minorFee = 0, double majorFee = 0, int months = 0, double vat = 0.08);

    int getRentalMonths() const;
    void setRentalMonths(int months);

    double calculateRentalFee() const;
};

// --- [payment_calculator\ComicDamageFeeCalculator.h] ---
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

// --- [payment_calculator\BoardGameFeeCalculator.h] ---
class BoardGameFeeCalculator : public FeeCalculator {
protected:
    double rentalPricePerHour;
    double lateFeePerDay;
    double damageFeeMinor;
    double damageFeeMajor;

public:
    BoardGameFeeCalculator(double pricePerHour = 0, double lateFee = 0,
        double minorFee = 0, double majorFee = 0, double vat = 0.08);

    double getRentalPricePerHour() const;
    double getLateFeePerDay() const;
    double getDamageFeeMinor() const;
    double getDamageFeeMajor() const;

    void setRentalPricePerHour(double price);
    void setLateFeePerDay(double fee);
    void setDamageFeeMinor(double fee);
    void setDamageFeeMajor(double fee);
};

// --- [payment_calculator\BoardGameRentalFeeCalculator.h] ---
class BoardGameRentalFeeCalculator : public BoardGameFeeCalculator {
private:
    int rentalHours;

public:
    BoardGameRentalFeeCalculator(double pricePerHour = 0, double lateFee = 0,
        double minorFee = 0, double majorFee = 0, int hours = 0, double vat = 0.08);

    int getRentalHours() const;
    void setRentalHours(int hours);

    double calculateRentalFee() const;
};

// --- [payment_calculator\BoardGameDamageFeeCalculator.h] ---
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

// --- [payment_calculator\Payment.h] ---
enum PaymentStatus {
    UNPAID = 0,
    PAID = 1,
    REFUNDED = 2
};

struct PaymentResult {
    bool success;
    string message;

    PaymentResult(bool s = false, string msg = "") : success(s), message(msg) {}
};

class Payment {
private:
    string paymentID;
    string transactionID;
    double amount;
    double transactionFee;
    double totalAmount;
    string paymentDate;
    PaymentStatus status;

protected:
    // Cac ham protected cho lop con goi noi bo
    void updateTotalAmount();
    void setStatus(PaymentStatus s);
    string statusToString() const;

public:
    Payment(string id, string tid, double a, double fee = 0);
    virtual ~Payment() = default;

    string getPaymentID() const;
    string getTransactionID() const;
    double getAmount() const;
    double getTransactionFee() const;
    double getTotalAmount() const;
    string getPaymentDate() const;
    PaymentStatus getStatus() const;

    void setPaymentDate(string date);
    double calculateTotalAmount();

    virtual PaymentResult processPayment() = 0;
    virtual PaymentResult refundPayment();
    virtual void displayPayment() const;
};

// --- [payment_calculator\CashPayment.h] ---
class CashPayment : public Payment {
protected:
    double receivedAmount;
    double changeAmount;

public:
    CashPayment(string id, string tid, double a, double received, double fee = 0);

    double getReceivedAmount() const;
    double getChangeAmount() const;

    bool verifyCashAmount() const;
    double calculateChange();

    PaymentResult processPayment() override;
    void displayPayment() const override;
};

// --- [payment_calculator\CashAtCounter.h] ---
class CashAtCounter : public CashPayment {
private:
    string counterID;
    string staffID;
    string cashierName;

public:
    CashAtCounter(string id, string tid, double a, double received,
        string cid, string sid, string cashier, double fee = 0);

    string getCounterID() const;
    string getStaffID() const;
    string getCashierName() const;
    void setCashierName(string name);

    PaymentResult processPayment() override;
    void displayPayment() const override;
};

// --- [payment_calculator\BankTransferPayment.h] ---
class BankTransferPayment : public Payment {
protected:
    string bankName;
    string transactionReference;
    string accountNumber;

public:
    BankTransferPayment(string id, string tid, double a,
        string bank, string reference, string account, double fee = 0);

    string getBankName() const;
    string getTransactionReference() const;
    string getAccountNumber() const;

    bool checkReference() const;
    bool verifyBankTransfer() const;

    PaymentResult processPayment() override;
    void displayPayment() const override;
};

// --- [payment_calculator\QRBankTransfer.h] ---
class QRBankTransfer : public BankTransferPayment {
private:
    string QRcode;
    string transferContent;

public:
    QRBankTransfer(string id, string tid, double a,
        string bank, string reference, string account,
        string qr, string content, double fee = 0);

    string getQRCode() const;
    string getTransferContent() const;

    string generateQRCode();
    bool verifyQRTransaction() const;

    PaymentResult processPayment() override;
    void displayPayment() const override;
};

// --- [payment_calculator\CreditCardPayment.h] ---
class CreditCardPayment : public BankTransferPayment {
private:
    string cardHolderName;
    string cardLast4Digits;
    string cardType;
    string posTerminalID;

public:
    CreditCardPayment(string id, string tid, double a,
        string bank, string reference,
        string holder, string last4,
        string type, string posID, double fee = 0);

    string getCardHolderName() const;
    string getCardLast4Digits() const;
    string getCardType() const;
    string getPosTerminalID() const;

    bool verifyCardInfo() const;

    PaymentResult processPayment() override;
    void displayPayment() const override;
};

// --- [payment_calculator\EWalletPayment.h] ---
class EWalletPayment : public Payment {
protected:
    string walletProvider;
    string walletID;
    string transactionCode;

public:
    EWalletPayment(string id, string tid, double a,
        string provider, string wid, string code, double fee = 0);

    string getWalletProvider() const;
    string getWalletID() const;
    string getTransactionCode() const;

    bool verifyWallet() const;
    bool confirmTransaction() const;

    PaymentResult processPayment() override;
    void displayPayment() const override;
};

// --- [payment_calculator\MomoPayment.h] ---
class MomoPayment : public EWalletPayment {
private:
    string momoStatus;

public:
    MomoPayment(string id, string tid, double a,
        string account, string code, double fee = 0);

    string getMomoStatus() const;
    bool verifyMomoAccount() const;

    PaymentResult processPayment() override;
    void displayPayment() const override;
};

// --- [payment_calculator\ZaloPayPayment.h] ---
class ZaloPayPayment : public EWalletPayment {
private:
    string zaloPayStatus;

public:
    ZaloPayPayment(string id, string tid, double a,
        string account, string code, double fee = 0);

    string getZaloPayStatus() const;
    bool verifyZaloPayAccount() const;

    PaymentResult processPayment() override;
    void displayPayment() const override;
};

// --- [payment_calculator\FeeCalculator.cpp] ---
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

// --- [payment_calculator\ComicBookFeeCalculator.cpp] ---
ComicBookFeeCalculator::ComicBookFeeCalculator(double pricePerMonth, double lateFee,
    double minorFee, double majorFee, double vat)
    : FeeCalculator(vat),
    rentalPricePerMonth(clampNonNegative(pricePerMonth)),
    lateFeePerDay(clampNonNegative(lateFee)),
    damageFeeMinor(clampNonNegative(minorFee)),
    damageFeeMajor(clampNonNegative(majorFee)) {
}

double ComicBookFeeCalculator::getRentalPricePerMonth() const { return rentalPricePerMonth; }
double ComicBookFeeCalculator::getLateFeePerDay() const { return lateFeePerDay; }
double ComicBookFeeCalculator::getDamageFeeMinor() const { return damageFeeMinor; }
double ComicBookFeeCalculator::getDamageFeeMajor() const { return damageFeeMajor; }

void ComicBookFeeCalculator::setRentalPricePerMonth(double price) {
    rentalPricePerMonth = clampNonNegative(price);
}
void ComicBookFeeCalculator::setLateFeePerDay(double fee) {
    lateFeePerDay = clampNonNegative(fee);
}
void ComicBookFeeCalculator::setDamageFeeMinor(double fee) {
    damageFeeMinor = clampNonNegative(fee);
}
void ComicBookFeeCalculator::setDamageFeeMajor(double fee) {
    damageFeeMajor = clampNonNegative(fee);
}

// --- [payment_calculator\ComicRentalFeeCalculator.cpp] ---
ComicRentalFeeCalculator::ComicRentalFeeCalculator(double pricePerMonth, double lateFee,
    double minorFee, double majorFee, int months, double vat)
    : ComicBookFeeCalculator(pricePerMonth, lateFee, minorFee, majorFee, vat),
    rentalMonths(months >= 0 ? months : 0) {
}

int ComicRentalFeeCalculator::getRentalMonths() const { return rentalMonths; }

void ComicRentalFeeCalculator::setRentalMonths(int months) {
    if (months >= 0) rentalMonths = months;
}

double ComicRentalFeeCalculator::calculateRentalFee() const {
    // Truy xuat truc tiep bien protected rentalPricePerMonth tu lop cha
    return rentalPricePerMonth * rentalMonths;
}

// --- [payment_calculator\ComicDamageFeeCalculator.cpp] ---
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

// --- [payment_calculator\BoardGameFeeCalculator.cpp] ---
BoardGameFeeCalculator::BoardGameFeeCalculator(double pricePerHour, double lateFee,
    double minorFee, double majorFee, double vat)
    : FeeCalculator(vat),
    rentalPricePerHour(clampNonNegative(pricePerHour)),
    lateFeePerDay(clampNonNegative(lateFee)),
    damageFeeMinor(clampNonNegative(minorFee)),
    damageFeeMajor(clampNonNegative(majorFee)) {
}

double BoardGameFeeCalculator::getRentalPricePerHour() const { return rentalPricePerHour; }
double BoardGameFeeCalculator::getLateFeePerDay() const { return lateFeePerDay; }
double BoardGameFeeCalculator::getDamageFeeMinor() const { return damageFeeMinor; }
double BoardGameFeeCalculator::getDamageFeeMajor() const { return damageFeeMajor; }

void BoardGameFeeCalculator::setRentalPricePerHour(double price) {
    rentalPricePerHour = clampNonNegative(price);
}
void BoardGameFeeCalculator::setLateFeePerDay(double fee) {
    lateFeePerDay = clampNonNegative(fee);
}
void BoardGameFeeCalculator::setDamageFeeMinor(double fee) {
    damageFeeMinor = clampNonNegative(fee);
}
void BoardGameFeeCalculator::setDamageFeeMajor(double fee) {
    damageFeeMajor = clampNonNegative(fee);
}

// --- [payment_calculator\BoardGameRentalFeeCalculator.cpp] ---
BoardGameRentalFeeCalculator::BoardGameRentalFeeCalculator(double pricePerHour, double lateFee,
    double minorFee, double majorFee, int hours, double vat)
    : BoardGameFeeCalculator(pricePerHour, lateFee, minorFee, majorFee, vat),
    rentalHours(hours >= 0 ? hours : 0) {
}

int BoardGameRentalFeeCalculator::getRentalHours() const { return rentalHours; }

void BoardGameRentalFeeCalculator::setRentalHours(int hours) {
    if (hours >= 0) rentalHours = hours;
}

double BoardGameRentalFeeCalculator::calculateRentalFee() const {
    return rentalPricePerHour * rentalHours;
}

// --- [payment_calculator\BoardGameDamageFeeCalculator.cpp] ---
BoardGameDamageFeeCalculator::BoardGameDamageFeeCalculator(double pricePerHour, double lateFee,
    double minorFee, double majorFee, DamageLevel level, double vat)
    : BoardGameFeeCalculator(pricePerHour, lateFee, minorFee, majorFee, vat),
    damageLevel(level) {
}

DamageLevel BoardGameDamageFeeCalculator::getDamageLevel() const { return damageLevel; }
void BoardGameDamageFeeCalculator::setDamageLevel(DamageLevel level) { damageLevel = level; }

double BoardGameDamageFeeCalculator::calculateDamageFee() const {
    if (damageLevel == MINOR_DAMAGE) return damageFeeMinor;
    if (damageLevel == MAJOR_DAMAGE) return damageFeeMajor;
    return 0.0;
}

// --- [payment_calculator\Payment.cpp] ---
Payment::Payment(string id, string tid, double a, double fee)
    : paymentID(id), transactionID(tid),
    amount(a >= 0 ? a : 0),
    transactionFee(fee >= 0 ? fee : 0),
    totalAmount(0), paymentDate(""), status(UNPAID) {
    updateTotalAmount();
}

void Payment::updateTotalAmount() {
    totalAmount = amount + transactionFee;
}

void Payment::setStatus(PaymentStatus s) {
    status = s;
}

string Payment::statusToString() const {
    if (status == PAID) return "DA THANH TOAN";
    if (status == REFUNDED) return "DA HOAN TIEN";
    return "CHUA THANH TOAN";
}

string Payment::getPaymentID() const { return paymentID; }
string Payment::getTransactionID() const { return transactionID; }
double Payment::getAmount() const { return amount; }
double Payment::getTransactionFee() const { return transactionFee; }
double Payment::getTotalAmount() const { return totalAmount; }
string Payment::getPaymentDate() const { return paymentDate; }
PaymentStatus Payment::getStatus() const { return status; }

void Payment::setPaymentDate(string date) { paymentDate = date; }

double Payment::calculateTotalAmount() {
    updateTotalAmount();
    return totalAmount;
}

PaymentResult Payment::refundPayment() {
    if (status != PAID) {
        return PaymentResult(false, "Chi co the hoan tien cho giao dich da thanh toan.");
    }
    setStatus(REFUNDED);
    return PaymentResult(true, "Hoan tien thanh cong.");
}

void Payment::displayPayment() const {
    cout << "Ma thanh toan: " << paymentID << endl;
    cout << "Ma giao dich: " << transactionID << endl;
    cout << "So tien: " << amount << " VND" << endl;
    cout << "Phi giao dich: " << transactionFee << " VND" << endl;
    cout << "Tong thanh toan: " << totalAmount << " VND" << endl;
    cout << "Ngay thanh toan: " << (paymentDate.empty() ? "Chua cap nhat" : paymentDate) << endl;
    cout << "Trang thai: " << statusToString() << endl;
}

// --- [payment_calculator\CashPayment.cpp] ---
CashPayment::CashPayment(string id, string tid, double a, double received, double fee)
    : Payment(id, tid, a, fee),
    receivedAmount(received >= 0 ? received : 0),
    changeAmount(0) {
}

double CashPayment::getReceivedAmount() const { return receivedAmount; }
double CashPayment::getChangeAmount() const { return changeAmount; }

bool CashPayment::verifyCashAmount() const {
    return receivedAmount >= getTotalAmount();
}

double CashPayment::calculateChange() {
    if (verifyCashAmount()) {
        changeAmount = receivedAmount - getTotalAmount();
    }
    else {
        changeAmount = 0;
    }
    return changeAmount;
}

PaymentResult CashPayment::processPayment() {
    if (getStatus() == PAID) return PaymentResult(false, "Giao dich da duoc thanh toan.");
    if (getStatus() == REFUNDED) return PaymentResult(false, "Giao dich da hoan tien.");
    if (!verifyCashAmount()) return PaymentResult(false, "So tien khach dua khong du.");

    calculateChange();
    setStatus(PAID);
    return PaymentResult(true, "Thanh toan tien mat thanh cong.");
}

void CashPayment::displayPayment() const {
    Payment::displayPayment();
    cout << "Tien khach dua: " << receivedAmount << " VND" << endl;
    cout << "Tien thua: " << changeAmount << " VND" << endl;
}

// --- [payment_calculator\CashAtCounter.cpp] ---
CashAtCounter::CashAtCounter(string id, string tid, double a, double received,
    string cid, string sid, string cashier, double fee)
    : CashPayment(id, tid, a, received, fee),
    counterID(cid), staffID(sid), cashierName(cashier) {
}

string CashAtCounter::getCounterID() const { return counterID; }
string CashAtCounter::getStaffID() const { return staffID; }
string CashAtCounter::getCashierName() const { return cashierName; }
void CashAtCounter::setCashierName(string name) { cashierName = name; }

PaymentResult CashAtCounter::processPayment() {
    if (counterID.empty() || staffID.empty() || cashierName.empty()) {
        return PaymentResult(false, "Thong tin quay / thu ngan khong hop le.");
    }
    return CashPayment::processPayment();
}

void CashAtCounter::displayPayment() const {
    CashPayment::displayPayment();
    cout << "Ma quay: " << counterID << endl;
    cout << "Ma nhan vien: " << staffID << endl;
    cout << "Thu ngan: " << cashierName << endl;
}

// --- [payment_calculator\BankTransferPayment.cpp] ---
BankTransferPayment::BankTransferPayment(string id, string tid, double a,
    string bank, string reference, string account, double fee)
    : Payment(id, tid, a, fee),
    bankName(bank), transactionReference(reference), accountNumber(account) {
}

string BankTransferPayment::getBankName() const { return bankName; }
string BankTransferPayment::getTransactionReference() const { return transactionReference; }
string BankTransferPayment::getAccountNumber() const { return accountNumber; }

bool BankTransferPayment::checkReference() const {
    return !transactionReference.empty();
}

bool BankTransferPayment::verifyBankTransfer() const {
    return !bankName.empty() && checkReference() && !accountNumber.empty();
}

PaymentResult BankTransferPayment::processPayment() {
    if (getStatus() == PAID) return PaymentResult(false, "Giao dich da duoc thanh toan.");
    if (getStatus() == REFUNDED) return PaymentResult(false, "Giao dich da hoan tien.");
    if (!verifyBankTransfer()) return PaymentResult(false, "Thong tin chuyen khoan ngan hang khong hop le.");

    setStatus(PAID);
    return PaymentResult(true, "Chuyen khoan ngan hang thanh cong.");
}

void BankTransferPayment::displayPayment() const {
    Payment::displayPayment();
    cout << "Ngan hang: " << bankName << endl;
    cout << "Ma tham chieu: " << transactionReference << endl;
    cout << "So tai khoan: " << accountNumber << endl;
}

// --- [payment_calculator\QRBankTransfer.cpp] ---
QRBankTransfer::QRBankTransfer(string id, string tid, double a,
    string bank, string reference, string account,
    string qr, string content, double fee)
    : BankTransferPayment(id, tid, a, bank, reference, account, fee),
    QRcode(qr), transferContent(content) {
}

string QRBankTransfer::getQRCode() const { return QRcode; }
string QRBankTransfer::getTransferContent() const { return transferContent; }

string QRBankTransfer::generateQRCode() {
    QRcode = "QR|" + bankName + "|" + accountNumber + "|" + to_string((long long)getTotalAmount());
    return QRcode;
}

bool QRBankTransfer::verifyQRTransaction() const {
    return verifyBankTransfer() && !QRcode.empty() && !transferContent.empty();
}

PaymentResult QRBankTransfer::processPayment() {
    if (getStatus() == PAID) return PaymentResult(false, "Giao dich da duoc thanh toan.");
    if (getStatus() == REFUNDED) return PaymentResult(false, "Giao dich da hoan tien.");
    if (QRcode.empty()) generateQRCode();
    if (!verifyQRTransaction()) return PaymentResult(false, "Thong tin chuyen khoan QR khong hop le.");

    setStatus(PAID);
    return PaymentResult(true, "Thanh toan bang ma QR thanh cong.");
}

void QRBankTransfer::displayPayment() const {
    BankTransferPayment::displayPayment();
    cout << "Ma QR: " << QRcode << endl;
    cout << "Noi dung chuyen khoan: " << transferContent << endl;
}

// --- [payment_calculator\CreditCardPayment.cpp] ---
CreditCardPayment::CreditCardPayment(string id, string tid, double a,
    string bank, string reference,
    string holder, string last4,
    string type, string posID, double fee)
    : BankTransferPayment(id, tid, a, bank, reference, "CARD-" + last4, fee),
    cardHolderName(holder), cardLast4Digits(last4),
    cardType(type), posTerminalID(posID) {
}

string CreditCardPayment::getCardHolderName() const { return cardHolderName; }
string CreditCardPayment::getCardLast4Digits() const { return cardLast4Digits; }
string CreditCardPayment::getCardType() const { return cardType; }
string CreditCardPayment::getPosTerminalID() const { return posTerminalID; }

bool CreditCardPayment::verifyCardInfo() const {
    return !cardHolderName.empty() &&
        cardLast4Digits.length() == 4 &&
        !cardType.empty() &&
        !posTerminalID.empty() &&
        verifyBankTransfer();
}

PaymentResult CreditCardPayment::processPayment() {
    if (getStatus() == PAID) return PaymentResult(false, "Giao dich da duoc thanh toan.");
    if (getStatus() == REFUNDED) return PaymentResult(false, "Giao dich da hoan tien.");
    if (!verifyCardInfo()) return PaymentResult(false, "Thong tin the tin dung khong hop le.");

    setStatus(PAID);
    return PaymentResult(true, "Quet the tin dung thanh cong (mo phong POS).");
}

void CreditCardPayment::displayPayment() const {
    Payment::displayPayment();
    cout << "Ngan hang phat hanh: " << bankName << endl;
    cout << "Ma tham chieu POS: " << transactionReference << endl;
    cout << "Loai the: " << cardType << endl;
    cout << "So the: **** **** **** " << cardLast4Digits << endl;
    cout << "Chu the: " << cardHolderName << endl;
    cout << "Ma may POS: " << posTerminalID << endl;
}

// --- [payment_calculator\EWalletPayment.cpp] ---
EWalletPayment::EWalletPayment(string id, string tid, double a,
    string provider, string wid, string code, double fee)
    : Payment(id, tid, a, fee),
    walletProvider(provider), walletID(wid), transactionCode(code) {
}

string EWalletPayment::getWalletProvider() const { return walletProvider; }
string EWalletPayment::getWalletID() const { return walletID; }
string EWalletPayment::getTransactionCode() const { return transactionCode; }

bool EWalletPayment::verifyWallet() const {
    return !walletProvider.empty() && !walletID.empty();
}

bool EWalletPayment::confirmTransaction() const {
    return verifyWallet() && !transactionCode.empty();
}

PaymentResult EWalletPayment::processPayment() {
    if (getStatus() == PAID) return PaymentResult(false, "Giao dich da duoc thanh toan.");
    if (getStatus() == REFUNDED) return PaymentResult(false, "Giao dich da hoan tien.");
    if (!confirmTransaction()) return PaymentResult(false, "Thong tin vi dien tu khong hop le.");

    setStatus(PAID);
    return PaymentResult(true, "Thanh toan qua vi dien tu thanh cong.");
}

void EWalletPayment::displayPayment() const {
    Payment::displayPayment();
    cout << "Nha cung cap vi: " << walletProvider << endl;
    cout << "Tai khoan vi: " << walletID << endl;
    cout << "Ma giao dich vi: " << transactionCode << endl;
}

// --- [payment_calculator\MomoPayment.cpp] ---
MomoPayment::MomoPayment(string id, string tid, double a,
    string account, string code, double fee)
    : EWalletPayment(id, tid, a, "MoMo", account, code, fee),
    momoStatus("READY") {
}

string MomoPayment::getMomoStatus() const { return momoStatus; }

bool MomoPayment::verifyMomoAccount() const {
    return verifyWallet();
}

PaymentResult MomoPayment::processPayment() {
    if (getStatus() == PAID) return PaymentResult(false, "Giao dich da duoc thanh toan.");
    if (getStatus() == REFUNDED) return PaymentResult(false, "Giao dich da hoan tien.");
    if (!confirmTransaction()) {
        momoStatus = "FAILED";
        return PaymentResult(false, "Xac thuc vi MoMo that bai.");
    }

    momoStatus = "SUCCESS";
    setStatus(PAID);
    return PaymentResult(true, "Thanh toan qua vi MoMo thanh cong.");
}

void MomoPayment::displayPayment() const {
    EWalletPayment::displayPayment();
    cout << "Trang thai MoMo: " << momoStatus << endl;
}

// --- [payment_calculator\ZaloPayPayment.cpp] ---
ZaloPayPayment::ZaloPayPayment(string id, string tid, double a,
    string account, string code, double fee)
    : EWalletPayment(id, tid, a, "ZaloPay", account, code, fee),
    zaloPayStatus("READY") {
}

string ZaloPayPayment::getZaloPayStatus() const { return zaloPayStatus; }

bool ZaloPayPayment::verifyZaloPayAccount() const {
    return verifyWallet();
}

PaymentResult ZaloPayPayment::processPayment() {
    if (getStatus() == PAID) return PaymentResult(false, "Giao dich da duoc thanh toan.");
    if (getStatus() == REFUNDED) return PaymentResult(false, "Giao dich da hoan tien.");
    if (!confirmTransaction()) {
        zaloPayStatus = "FAILED";
        return PaymentResult(false, "Xac thuc vi ZaloPay that bai.");
    }

    zaloPayStatus = "SUCCESS";
    setStatus(PAID);
    return PaymentResult(true, "Thanh toan qua vi ZaloPay thanh cong.");
}

void ZaloPayPayment::displayPayment() const {
    EWalletPayment::displayPayment();
    cout << "Trang thai ZaloPay: " << zaloPayStatus << endl;
}

// ============================================================================
// PHẦN 6: TIỆN ÍCH NHẬP LIỆU DÙNG CHUNG & DỮ LIỆU CHUNG TOÀN CỬA HÀNG (StoreSystem)
// ============================================================================

namespace unified_io {

inline string trimStr(const string& s) {
    size_t offset = 0;
    if (s.size() >= 3 &&
        static_cast<unsigned char>(s[0]) == 0xEF &&
        static_cast<unsigned char>(s[1]) == 0xBB &&
        static_cast<unsigned char>(s[2]) == 0xBF) {
        offset = 3;
    }
    size_t start = s.find_first_not_of(" \t\r\n", offset);
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

inline string toLowerAscii(string s) {
    for (char& c : s) {
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    }
    return s;
}

inline string readLineSafe(const string& prompt, bool allowEmpty = false) {
    for (;;) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            throw InputClosed();
        }
        line = trimStr(line);
        if (allowEmpty || !line.empty()) {
            return line;
        }
        cout << "  -> Không được để trống! Vui lòng nhập lại.\n";
    }
}

inline int readIntRange(const string& prompt, int minVal, int maxVal) {
    for (;;) {
        string raw = readLineSafe(prompt, false);
        istringstream iss(raw);
        int val = 0;
        char extra = '\0';
        if ((iss >> val) && !(iss >> extra) && val >= minVal && val <= maxVal) {
            return val;
        }
        cout << "  -> Giá trị không hợp lệ! Nhập số nguyên từ " << minVal << " đến " << maxVal << ".\n";
    }
}

inline double readDoubleMin(const string& prompt, double minVal) {
    for (;;) {
        string raw = readLineSafe(prompt, false);
        istringstream iss(raw);
        double val = 0.0;
        char extra = '\0';
        if ((iss >> val) && !(iss >> extra) && isfinite(val) && val >= minVal) {
            return val;
        }
        cout << "  -> Số không hợp lệ! Nhập giá trị >= " << minVal << ".\n";
    }
}

inline bool readYesNo(const string& prompt) {
    for (;;) {
        string ans = toLowerAscii(readLineSafe(prompt, false));
        if (ans == "y" || ans == "yes" || ans == "1" || ans == "c" || ans == "co") return true;
        if (ans == "n" || ans == "no" || ans == "0" || ans == "k" || ans == "khong") return false;
        cout << "  -> Vui lòng nhập Y (Có) hoặc N (Không).\n";
    }
}

inline bool fileExists(const string& path) {
    ifstream f(path);
    return f.good();
}

inline string formatVND(double amount) {
    long long rounded = static_cast<long long>(llround(amount));
    bool neg = rounded < 0;
    string digits = to_string(neg ? -rounded : rounded);
    for (int i = static_cast<int>(digits.size()) - 3; i > 0; i -= 3) {
        digits.insert(static_cast<size_t>(i), ".");
    }
    return (neg ? "-" : "") + digits + " VND";
}

inline vector<string> splitCSVLineUnified(const string& line) {
    vector<string> fields;
    string field;
    bool insideQuotes = false;
    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (c == '\r') continue;
        if (c == '"') {
            if (insideQuotes && i + 1 < line.size() && line[i + 1] == '"') {
                field += '"';
                ++i;
            } else {
                insideQuotes = !insideQuotes;
            }
        } else if (c == ',' && !insideQuotes) {
            fields.push_back(field);
            field.clear();
        } else {
            field += c;
        }
    }
    fields.push_back(field);
    return fields;
}

} // namespace unified_io

// Dữ liệu chi tiết một dòng hàng trong đơn giao dịch liên kết
struct OrderLineItem {
    string productID;
    string productName;
    string productType;
    bool isRental = true;       // true = Thuê, false = Mua đứt
    bool isGame = false;        // true = BoardGame/CardGame (tính theo giờ), false = Sách/Truyện (tháng) hoặc Phụ kiện
    int quantity = 1;           // Số lượng sản phẩm (1 cho mỗi lượt thuê hoặc qty khi mua)
    int duration = 0;           // Số tháng (truyện) hoặc số giờ (boardgame); 0 nếu mua đứt
    double unitBaseFee = 0.0;   // Đơn giá thuê/mua sau chiết khấu sản phẩm
    double lineTotal = 0.0;     // Thành tiền dòng hàng trước giảm giá khách hàng
    double lateFeePerDay = 0.0;
    double minorDamageFee = 0.0;
    double majorDamageFee = 0.0;
    // Kết quả khi trả đồ
    int lateDays = 0;
    DamageLevel damageLevel = NO_DAMAGE;
    double lateFeePaid = 0.0;
    double damageFeePaid = 0.0;
};

// Bản ghi đơn hàng liên kết 5 phân hệ (KH - Kho SP - NV - Thanh toán - Đánh giá)
struct StoreOrder {
    string orderID;
    string orderDate;
    string customerID;
    string customerName;
    string staffID;
    string staffName;
    string staffRole;
    vector<OrderLineItem> items;
    bool hasRentalItems = false;
    int totalRentedCount = 0;
    double subtotalBeforeCustomerDiscount = 0.0;
    double customerDiscountRate = 0.0;
    double customerDiscountAmount = 0.0;
    double subtotalAfterDiscount = 0.0;
    double vatAmount = 0.0;
    double finalPayable = 0.0;
    string paymentID;
    string paymentMethod;
    PaymentStatus paymentStatus = UNPAID;
    bool returned = false;
    double penaltyPaid = 0.0;
    string penaltyPaymentID;
};

// Trạng thái dùng chung của toàn bộ cửa hàng (RAII quản lý sạch bộ nhớ động)
class StoreSystem {
public:
    // Phân hệ 1: Sản phẩm & Tồn kho
    InventoryManager inventory;
    vector<Product*> products;
    map<string, pair<double, double>> damageFeeMap; // productID -> {minor, major}
    bool csvLoaded = false;

    // Phân hệ 2: Nhân viên
    StaffRoster staffRoster;

    // Phân hệ 3: Khách hàng
    vector<Customer*> customers;
    Date today;

    // Phân hệ 4: Đánh giá & Phản hồi
    FeedbackManager feedbackManager;

    // Phân hệ 5 & Liên kết: Đơn hàng & Lịch sử thanh toán
    vector<StoreOrder> orders;
    vector<Payment*> payments;
    int nextOrderSeq = 1;
    int nextPaymentSeq = 1;
    int nextFeedbackSeq = 100;

    StoreSystem() : today(6, 12, 2026) {
        try {
            StaffDate now = StaffDate::today();
            if (Date::isValid(now.getDay(), now.getMonth(), now.getYear())) {
                today = Date(now.getDay(), now.getMonth(), now.getYear());
            }
        } catch (...) {
            today = Date(6, 12, 2026);
        }
    }

    ~StoreSystem() {
        for (Product* p : products) delete p;
        products.clear();
        for (Customer* c : customers) delete c;
        customers.clear();
        for (Payment* pay : payments) delete pay;
        payments.clear();
    }

    StoreSystem(const StoreSystem&) = delete;
    StoreSystem& operator=(const StoreSystem&) = delete;

    // Thêm sản phẩm an toàn (tránh trùng mã ID)
    bool addProductIfMissing(Product* p) {
        if (!p) return false;
        if (inventory.findProduct(p->getProductID()) != nullptr) {
            delete p;
            return false;
        }
        products.push_back(p);
        inventory.registerProduct(p);
        return true;
    }

    // Đọc thêm bảng phí hư hỏng nhẹ/nặng từ file CSV để dùng cho ComicDamageFeeCalculator & BoardGameDamageFeeCalculator
    void loadDamageFeesFromCSV(const string& fileName) {
        ifstream file(fileName);
        if (!file.is_open()) return;
        string line;
        if (!getline(file, line)) return;
        if (line.size() >= 3 &&
            static_cast<unsigned char>(line[0]) == 0xEF &&
            static_cast<unsigned char>(line[1]) == 0xBB &&
            static_cast<unsigned char>(line[2]) == 0xBF) {
            line = line.substr(3);
        }
        vector<string> headers = unified_io::splitCSVLineUnified(line);
        map<string, size_t> col;
        for (size_t i = 0; i < headers.size(); ++i) {
            col[unified_io::trimStr(headers[i])] = i;
        }
        auto getCol = [&](const vector<string>& row, const string& key) -> string {
            auto it = col.find(key);
            if (it == col.end() || it->second >= row.size()) return "";
            return unified_io::trimStr(row[it->second]);
        };
        while (getline(file, line)) {
            if (unified_io::trimStr(line).empty()) continue;
            vector<string> row = unified_io::splitCSVLineUnified(line);
            string id = getCol(row, "product_id");
            if (id.empty()) continue;
            double minorFee = 0.0, majorFee = 0.0;
            try {
                string sMin = getCol(row, "damage_fee_minor_vnd");
                string sMaj = getCol(row, "damage_fee_major_vnd");
                if (!sMin.empty()) minorFee = stod(sMin);
                if (!sMaj.empty()) majorFee = stod(sMaj);
            } catch (...) {}
            damageFeeMap[id] = {minorFee, majorFee};
        }
    }

    pair<double, double> getDamageFeesForProduct(const Product* p) const {
        if (!p) return {10000.0, 30000.0};
        auto it = damageFeeMap.find(p->getProductID());
        if (it != damageFeeMap.end() && (it->second.first > 0.0 || it->second.second > 0.0)) {
            return it->second;
        }
        double ref = p->getReplacementCost();
        if (ref <= 0.0) ref = p->getBasePrice();
        if (ref <= 0.0) ref = 100000.0;
        return {round(ref * 0.2), round(ref * 0.6)};
    }

    // Nạp 10 sản phẩm mẫu đại diện đủ 10 lớp cụ thể (3 nhánh: Sách, Trò chơi, Phụ kiện)
    int loadSampleProducts() {
        int added = 0;
        if (addProductIfMissing(new StandardComic(
                "CB01", "Doraemon - Tap 1 (Mau)", 5, AVAILABLE,
                "Fujiko F. Fujio", "NXB Kim Dong", "Thieu nhi",
                1, 5000, 30000, true, 1500, 30000))) ++added;
        if (addProductIfMissing(new CollectorComic(
                "CC01", "Berserk Deluxe Vol.1", 2, AVAILABLE,
                "Kentaro Miura", "IPM", "Dark Fantasy",
                1, 25000, 450000, "DELUXE-001", 200000, 0.10, 10000, 500000))) ++added;
        if (addProductIfMissing(new MangaSet(
                "MS01", "Bo Dragon Ball (42 tap)", 1260000, 3, AVAILABLE,
                "Akira Toriyama", "NXB Kim Dong", "Hanh dong",
                42, 0.15, 150000, 5000, 1260000))) ++added;
        if (addProductIfMissing(new LightNovel(
                "LN01", "Sword Art Online Vol.1", 6, AVAILABLE,
                "Reki Kawahara", "IPM", "Fantasy",
                320, "Nguyen Minh", 12000, 115000, 3000, 115000))) ++added;
        if (addProductIfMissing(new BoardGame(
                "BG01", "Pandemic (Mau)", 3, AVAILABLE,
                "Z-Man Games", 2, 4, 1, 8, 35000, 20000, 900000))) ++added;
        if (addProductIfMissing(new StrategyBoardGame(
                "SB01", "Brass: Birmingham", 2, AVAILABLE,
                "Roxley", 2, 4, 3, 14, 45000, 5, 20000, 25000, 2400000))) ++added;
        if (addProductIfMissing(new PartyBoardGame(
                "PB01", "Codenames Party", 4, AVAILABLE,
                "CGE", 4, 8, 1, 10, 30000, true, 0.15, 15000, 600000))) ++added;
        if (addProductIfMissing(new CardGame(
                "CG01", "UNO Flip", 4, AVAILABLE,
                "Mattel", 2, 10, 1, 7, 112, "Gia dinh", 20000, 15000, 250000))) ++added;
        if (addProductIfMissing(new CardSleeve(
                "CS01", "Dragon Shield Matte", 180000, 10, AVAILABLE,
                "Dragon Shield", "Polypropylene", 0, "63.5x88mm", 100))) ++added;
        if (addProductIfMissing(new DiceSet(
                "DS01", "Chessex Polyhedral Set", 250000, 8, AVAILABLE,
                "Chessex", "Acrylic", 6, 7, "7-piece Polyhedral"))) ++added;
        return added;
    }

    // Tìm đường dẫn file CSV linh hoạt (thư mục hiện tại hoặc thư mục payment_calculator/)
    string resolveCSVPath(const string& fileName) const {
        if (unified_io::fileExists(fileName)) return fileName;
        if (unified_io::fileExists("payment_calculator/" + fileName)) return "payment_calculator/" + fileName;
        return "";
    }

    // Nạp dữ liệu CSV vào kho dùng chung (tránh nạp trùng nếu đã nạp)
    int loadCSVProducts() {
        if (csvLoaded) return 0;
        string comicPath = resolveCSVPath("comic_books.csv");
        string bgPath = resolveCSVPath("board_games.csv");
        if (comicPath.empty() && bgPath.empty()) return 0;

        vector<Product*> tempList;
        if (!comicPath.empty()) {
            inventory.docFileComicBooks(comicPath, tempList, true);
            loadDamageFeesFromCSV(comicPath);
        }
        if (!bgPath.empty()) {
            inventory.docFileBoardGames(bgPath, tempList);
            loadDamageFeesFromCSV(bgPath);
        }
        int added = 0;
        for (Product* p : tempList) {
            if (addProductIfMissing(p)) ++added;
        }
        if (added > 0) csvLoaded = true;
        return added;
    }

    // Nạp 4 nhân viên mẫu đại diện đủ 4 chức vụ
    int loadSampleStaff() {
        if (staffRoster.size() > 0) return 0;
        int added = 0;
        try {
            staffRoster.hire<Cashier>("Nguyễn Thị Thu Hà", "0901234561", StaffDate(10, 1, 2024), 7500000, 1, ShiftType::Morning);
            ++added;
            staffRoster.hire<InventoryClerk>("Trần Quốc Bảo", "0901234562", StaffDate(15, 3, 2024), 8000000, StoreArea::General);
            ++added;
            staffRoster.hire<StoreManager>("Lê Minh Khang", "0901234563", StaffDate(1, 6, 2023), 15000000);
            ++added;
            staffRoster.hire<SalesAssistant>("Phạm Thảo Vy", "0901234564", StaffDate(20, 8, 2024), 7000000, StoreArea::Boardgames, 25000000);
            ++added;
        } catch (const exception& e) {
            cout << "  [Cảnh báo nạp mẫu NV]: " << e.what() << "\n";
        }
        return added;
    }

    // Tìm khách hàng theo mã ID
    Customer* findCustomerById(const string& id) const {
        for (Customer* c : customers) {
            if (c->getCustomerId() == id) return c;
        }
        return nullptr;
    }

    // Nạp 6 khách hàng mẫu đại diện đủ 6 loại
    int loadSampleCustomers() {
        int added = 0;
        auto addIf = [&](const string& id, Customer* c) {
            if (!findCustomerById(id)) {
                customers.push_back(c);
                ++added;
            } else {
                delete c;
            }
        };
        addIf("KH01", new RegularCustomer("KH01", "0901111111", "an@gmail.com", "Nguyễn Văn An", Date(15, 12, 2003), "Nam", "Quận 1, TP.HCM", 1));
        addIf("KH02", new StudentCustomer("KH02", "0902222222", "binh@hcmus.edu.vn", "Trần Thị Bình", Date(20, 12, 2005), "Nữ", "Thủ Đức, TP.HCM", "24130203", "ĐH KHTN", Date(31, 12, 2027), 2));
        addIf("KH03", new VIPCustomer("KH03", "0903333333", "cuong@gmail.com", "Lê Hoàng Cường", Date(10, 5, 1998), "Nam", "Quận 3, TP.HCM", Date(30, 6, 2027), 120000, 4));
        addIf("DT01", new CafePartnerCustomer("DT01", "0904444444", "contact@boardcafe.vn", "BoardGame Coffee", "Quận 10, TP.HCM", 12, 25));
        addIf("DT02", new ClubCustomer("DT02", "0905555555", "clb@hcmus.edu.vn", "CLB BoardGame KHTN", "Quận 5, TP.HCM", "Trường học", 55, 10));
        addIf("DT03", new EventPartnerCustomer("DT03", "0906666666", "event@fpt.vn", "FPT Teambuilding", "Quận 7, TP.HCM", "Summer Camp", 3, 18));
        return added;
    }

    // Nạp 9 đánh giá mẫu đại diện đủ 8 lớp con + 1 mẫu bất thường
    int loadSampleFeedbacks() {
        int added = 0;
        try {
            Feedback* fb1 = new ComicPurchaseFeedback(
                FeedbackInfo{"FB01", "Nguyễn Văn An", "One Piece Vol. 100", 5, "In sac net, dong goi cuc ky can than!"},
                5, 5, 5, true);
            fb1->markHelpful(); fb1->markHelpful(); fb1->markHelpful();
            fb1->replyByStore("Cam on ban An da ung ho ban suu tam!");
            if (feedbackManager.addFeedback(fb1)) ++added;
        } catch (const exception&) {}

        try {
            Feedback* fb2 = new ComicRentalFeedback(
                FeedbackInfo{"FB02", "Trần Thị Bình", "Doraemon - Tập 1", 2, "Trang 42 bi rach nhe gan gay sach."},
                7, true, 1, true, "Rach trang 42 gan gay");
            fb2->markHelpful();
            if (feedbackManager.addFeedback(fb2)) ++added;
        } catch (const exception&) {}

        try {
            Feedback* fb3 = new BoardGameRentalFeedback(
                FeedbackInfo{"FB03", "Lê Hoàng Cường", "Catan", 3, "Choi vui nhung bi thieu quan trong hop."},
                3, true, 3, 4, "1 xuc xac, 2 nha do");
            fb3->markHelpful(); fb3->markHelpful();
            if (feedbackManager.addFeedback(fb3)) ++added;
        } catch (const exception&) {}

        try {
            Feedback* fb4 = new BoardGameRentalFeedback(
                FeedbackInfo{"FB04", "Vo Thanh Nam", "Catan", 5, "Hop moi tinh, du 100% linh kien, luat de hieu!"},
                4, true, 5, 5, "");
            if (feedbackManager.addFeedback(fb4)) ++added;
        } catch (const exception&) {}

        try {
            Feedback* fb5 = new BuybackFeedback(
                FeedbackInfo{"FB05", "Pham Quoc Dung", "Conan Vol. 1-20", 4, "Gia thu mua hop ly, duyet nhanh."},
                "Comic Set", 4, 5, true);
            if (feedbackManager.addFeedback(fb5)) ++added;
        } catch (const exception&) {}

        try {
            Feedback* fb6 = new TableSessionFeedback(
                FeedbackInfo{"FB06", "Hoang Khanh Vy", "Chi nhanh Quan 1", 3, "Quan dep nhung cuoi tuan cho ban hoi lau."},
                "B04", 4, 5, 35);
            if (feedbackManager.addFeedback(fb6)) ++added;
        } catch (const exception&) {}

        try {
            Feedback* fb7 = new MembershipFeedback(
                FeedbackInfo{"FB07", "Lê Hoàng Cường", "Goi Hoi Vien Quan 1", 3, "Mien coc rat tien nhung it uu dai giam gia truyen moi."},
                4, 10, "VIP", 2, false);
            if (feedbackManager.addFeedback(fb7)) ++added;
        } catch (const exception&) {}

        try {
            Feedback* fb8 = new CafeDrinkFeedback(
                FeedbackInfo{"FB08", "Trần Thị Bình", "Quay Cafe Quan 1", 1, "Tra dao rat ngon, gia sinh vien, ra nuoc nhanh!"},
                5, 5, "Tra dao cam sa", 5, 5);
            fb8->markHelpful();
            if (feedbackManager.addFeedback(fb8)) ++added;
        } catch (const exception&) {}

        try {
            Feedback* fb9 = new SupportFeedback(
                FeedbackInfo{"FB09", "Nguyễn Văn An", "Quay Ho Tro Quan 1", 2, "Doi cuon truyen loi in ma phai cho hen ngay hom sau."},
                4, 25, "Doi truyen loi in", 2, false);
            if (feedbackManager.addFeedback(fb9)) ++added;
        } catch (const exception&) {}

        return added;
    }

    string generateOrderID() {
        ostringstream oss;
        oss << "ORD" << setfill('0') << setw(4) << nextOrderSeq++;
        return oss.str();
    }

    string generatePaymentID() {
        ostringstream oss;
        oss << "PM" << setfill('0') << setw(4) << nextPaymentSeq++;
        return oss.str();
    }

    string generateFeedbackID() {
        while (true) {
            ostringstream oss;
            oss << "FB" << nextFeedbackSeq++;
            if (feedbackManager.findById(oss.str()) == nullptr) {
                return oss.str();
            }
        }
    }
};

// ============================================================================
// PHẦN 7: 5 MENU PHÂN HỆ ĐỘC LẬP (HOẠT ĐỘNG TRÊN DỮ LIỆU CHUNG CỦA StoreSystem)
// ============================================================================

// ----------------------------------------------------------------------------
// 7.1. PHÂN HỆ SẢN PHẨM & TỒN KHO (Product & InventoryManager)
// ----------------------------------------------------------------------------
namespace product_ui {

void runPolymorphismDemo(StoreSystem& store) {
    cout << fixed << setprecision(0);
    cout << "\n=============================================================\n";
    cout << "  DEMO ĐA HÌNH & KẾ THỪA - PHÂN HỆ SẢN PHẨM & TỒN KHO\n";
    cout << "=============================================================\n";

    int addedSamples = store.loadSampleProducts();
    if (addedSamples > 0) {
        cout << "  -> Đã bổ sung " << addedSamples << " sản phẩm mẫu đại diện đủ 10 lớp cụ thể.\n";
    }

    const vector<string> demoIds = {
        "CB01", "CC01", "MS01", "LN01", "BG01", "SB01", "PB01", "CG01", "CS01", "DS01"
    };

    cout << "\n[1] DANH MỤC 10 LỚP SẢN PHẨM & ĐA HÌNH TÍNH PHÍ (Product*)\n";
    cout << "-------------------------------------------------------------\n";
    for (const string& id : demoIds) {
        Product* p = store.inventory.findProduct(id);
        if (!p) continue;
        cout << " [" << p->getProductID() << "] "
             << left << setw(18) << p->getProductType()
             << "| Thue(3): " << right << setw(7) << p->calculateRentalFee(3)
             << " | Mua(1): " << setw(7) << p->calculatePurchaseFee(1) << "\n";
    }

    cout << "\n[2] CHI TIẾT SẢN PHẨM TIÊU BIỂU (IProductInfo::display())\n";
    cout << "-------------------------------------------------------------\n";
    if (Product* cc = store.inventory.findProduct("CC01")) {
        cc->display();
    }

    cout << "\n[3] ƯU ĐÃI - ĐA KẾ THỪA IDiscountable (Giá gốc: 200000 VND)\n";
    cout << "-------------------------------------------------------------\n";
    for (const string& id : demoIds) {
        Product* p = store.inventory.findProduct(id);
        if (!p) continue;
        IDiscountable* uuDai = dynamic_cast<IDiscountable*>(p);
        if (uuDai != nullptr) {
            cout << " - " << left << setw(16) << p->getProductType()
                 << "| Giam: " << right << setw(2) << (uuDai->getDiscountRate() * 100.0) << "%"
                 << " | Sau giam: " << setw(6) << uuDai->getFinalPrice(200000.0) << " VND\n";
        }
    }

    cout << "\n[4] THỐNG KÊ TỒN KHO HIỆN TẠI TRONG InventoryManager\n";
    cout << "-------------------------------------------------------------\n";
    cout << " Tổng mặt hàng đang theo dõi : " << store.inventory.getTotalTrackedProducts() << "\n";
    cout << " StandardComic : " << store.inventory.countByType("StandardComic")
         << " | CollectorComic : " << store.inventory.countByType("CollectorComic")
         << " | MangaSet : " << store.inventory.countByType("MangaSet")
         << " | LightNovel : " << store.inventory.countByType("LightNovel") << "\n";
    cout << " BoardGame     : " << store.inventory.countByType("BoardGame")
         << " | StrategyBG     : " << store.inventory.countByType("StrategyBoardGame")
         << " | PartyBG  : " << store.inventory.countByType("PartyBoardGame")
         << " | CardGame   : " << store.inventory.countByType("CardGame") << "\n";
    cout << " CardSleeve    : " << store.inventory.countByType("CardSleeve")
         << " | DiceSet        : " << store.inventory.countByType("DiceSet") << "\n";
    cout << "=============================================================\n";
}

void listProductsMenu(const StoreSystem& store) {
    if (store.products.empty()) {
        cout << "  -> Kho hiện đang trống. Chọn mục 5 hoặc 6 để nạp sản phẩm!\n";
        return;
    }
    cout << "\n--- LỌC DANH SÁCH SẢN PHẨM ---\n";
    cout << "1. Tất cả (hiển thị tối đa 30 sản phẩm đầu)\n";
    cout << "2. Nhóm Sách / Truyện tranh (BookProduct)\n";
    cout << "3. Nhóm Board Game / Card Game (GameProduct)\n";
    cout << "4. Nhóm Phụ kiện (AccessoryProduct)\n";
    cout << "5. Tìm theo từ khóa tên / mã sản phẩm\n";
    int opt = unified_io::readIntRange("Chọn (1-5): ", 1, 5);

    string kw;
    if (opt == 5) {
        kw = unified_io::toLowerAscii(unified_io::readLineSafe("Nhập từ khóa mã/tên SP: "));
    }

    cout << "\n" << left << setw(10) << "Ma SP"
         << setw(34) << "Ten san pham"
         << setw(19) << "Phan loai"
         << right << setw(6) << "Ton"
         << setw(6) << "Giu"
         << "  " << left << setw(13) << "Trang thai" << "\n";
    cout << string(88, '-') << "\n";

    int shown = 0;
    int totalMatched = 0;
    for (Product* p : store.products) {
        bool match = false;
        if (opt == 1) match = true;
        else if (opt == 2) match = (dynamic_cast<BookProduct*>(p) != nullptr);
        else if (opt == 3) match = (dynamic_cast<GameProduct*>(p) != nullptr);
        else if (opt == 4) match = (dynamic_cast<AccessoryProduct*>(p) != nullptr);
        else if (opt == 5) {
            string idLow = unified_io::toLowerAscii(p->getProductID());
            string nameLow = unified_io::toLowerAscii(p->getName());
            match = (idLow.find(kw) != string::npos || nameLow.find(kw) != string::npos);
        }
        if (!match) continue;
        ++totalMatched;
        if (shown < 30) {
            string shortName = p->getName();
            if (shortName.size() > 32) shortName = shortName.substr(0, 29) + "...";
            cout << left << setw(10) << p->getProductID()
                 << setw(34) << shortName
                 << setw(19) << p->getProductType()
                 << right << setw(6) << p->getQuantity()
                 << setw(6) << store.inventory.getReservedCount(p->getProductID())
                 << "  " << left << setw(13) << p->getStatusText() << "\n";
            ++shown;
        }
    }
    cout << "=> Tìm thấy " << totalMatched << " sản phẩm";
    if (totalMatched > shown) cout << " (đang hiển thị " << shown << " dòng đầu; dùng mục tìm kiếm để lọc hẹp hơn)";
    cout << ".\n";
}

void inspectAndCalculate(StoreSystem& store) {
    string id = unified_io::readLineSafe("Nhập mã sản phẩm cần xem chi tiết: ");
    Product* p = store.inventory.findProduct(id);
    if (!p) {
        cout << "  -> Không tìm thấy sản phẩm mã '" << id << "'.\n";
        return;
    }
    cout << "\n";
    p->display();
    cout << "  Số lượng đang giữ chỗ (reserved): " << store.inventory.getReservedCount(id) << "\n";
    cout << fixed << setprecision(0);
    cout << "  Thử tính phí thuê (3 đơn vị): " << p->calculateRentalFee(3) << " VND\n";
    cout << "  Thử tính phí mua (1 sản phẩm): " << p->calculatePurchaseFee(1) << " VND\n";
    if (IDiscountable* disc = dynamic_cast<IDiscountable*>(p)) {
        cout << "  [IDiscountable] Tỷ lệ chiết khấu riêng: " << (disc->getDiscountRate() * 100.0) << "%\n";
    }
}

void stockOperations(StoreSystem& store) {
    string id = unified_io::readLineSafe("Nhập mã sản phẩm cần thao tác kho: ");
    Product* p = store.inventory.findProduct(id);
    if (!p) {
        cout << "  -> Không tìm thấy sản phẩm mã '" << id << "'.\n";
        return;
    }
    cout << "  Sản phẩm: " << p->getName()
         << " | Tồn: " << p->getQuantity()
         << " | Đang giữ chỗ: " << store.inventory.getReservedCount(id)
         << " | Trạng thái: " << p->getStatusText() << "\n";
    cout << "1. Giữ chỗ (reserveStock)   2. Giải phóng (releaseStock)\n";
    cout << "3. Nhập thêm (increaseStock) 4. Xuất kho (decreaseStock)   0. Hủy\n";
    int op = unified_io::readIntRange("Chọn thao tác (0-4): ", 0, 4);
    if (op == 0) return;
    int qty = unified_io::readIntRange("Nhập số lượng: ", 1, 10000);
    bool ok = false;
    if (op == 1) ok = store.inventory.reserveStock(id, qty);
    else if (op == 2) ok = store.inventory.releaseStock(id, qty);
    else if (op == 3) ok = store.inventory.increaseStock(id, qty);
    else if (op == 4) ok = store.inventory.decreaseStock(id, qty);

    if (ok) {
        cout << "  => Thao tác thành công! Tồn mới: " << p->getQuantity()
             << " | Giữ chỗ: " << store.inventory.getReservedCount(id)
             << " | " << p->getStatusText() << "\n";
    } else {
        cout << "  => Thao tác thất bại (không đủ tồn kho hoặc vượt số đang giữ chỗ).\n";
    }
}

void runMenu(StoreSystem& store) {
    for (;;) {
        cout << "\n========= PHÂN HỆ 1: SẢN PHẨM & TỒN KHO (" << store.inventory.getTotalTrackedProducts() << " SP) =========\n";
        cout << "1. Xem / Tìm kiếm / Lọc danh mục sản phẩm\n";
        cout << "2. Xem chi tiết sản phẩm & Tính phí đa hình\n";
        cout << "3. Nghiệp vụ kho (Giữ chỗ / Giải phóng / Nhập / Xuất)\n";
        cout << "4. Chạy Demo OOP đầy đủ 10 lớp sản phẩm & IDiscountable\n";
        cout << "5. Nạp dữ liệu từ comic_books.csv & board_games.csv\n";
        cout << "6. Nạp thêm 10 sản phẩm mẫu (đủ 3 nhánh Sách/Game/Phụ kiện)\n";
        cout << "0. Quay lại Menu chính\n";
        int ch = unified_io::readIntRange("Lựa chọn (0-6): ", 0, 6);
        if (ch == 0) return;
        if (ch == 1) listProductsMenu(store);
        else if (ch == 2) inspectAndCalculate(store);
        else if (ch == 3) stockOperations(store);
        else if (ch == 4) runPolymorphismDemo(store);
        else if (ch == 5) {
            int n = store.loadCSVProducts();
            if (n > 0) cout << "  => Đã nạp thành công " << n << " sản phẩm từ file CSV!\n";
            else if (store.csvLoaded) cout << "  => Dữ liệu CSV đã được nạp trước đó rồi.\n";
            else cout << "  => Không tìm thấy comic_books.csv / board_games.csv trong thư mục hiện tại.\n";
        } else if (ch == 6) {
            int n = store.loadSampleProducts();
            cout << "  => Đã nạp thêm " << n << " sản phẩm mẫu.\n";
        }
    }
}

} // namespace product_ui

// ----------------------------------------------------------------------------
// 7.2. PHÂN HỆ NHÂN VIÊN (Staff & StaffRoster)
// ----------------------------------------------------------------------------
namespace staff_ui {

string readLine(const string& prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) throw InputClosed();
    return trimmed(line);
}

template<class T>
T readNumber(const string& prompt, T minimum, T maximum) {
    for (;;) {
        istringstream parser(readLine(prompt));
        T value{};
        char extra;
        if ((parser >> value) && !(parser >> extra) &&
            isfinite(static_cast<double>(value)) && value >= minimum && value <= maximum)
            return value;
        cout << "Giá trị không hợp lệ. Nhập một số từ " << minimum << " đến " << maximum << ".\n";
    }
}

string readName() {
    for (;;) {
        const string name = readLine("Họ và tên: ");
        if (!name.empty() && name.size() <= STAFF_MAX_NAME_BYTES) return name;
        cout << "Họ tên không được trống và không quá 100 byte UTF-8.\n";
    }
}

string readPhone() {
    for (;;) {
        const string phone = readLine("Số điện thoại: ");
        if (validPhone(phone)) return phone;
        cout << "Số điện thoại phải có đúng 10 chữ số và bắt đầu bằng 0.\n";
    }
}

StaffDate readHireDate() {
    for (;;) {
        istringstream parser(readLine("Ngày vào làm (dd/mm/yyyy): "));
        int day, month, year;
        char firstSlash, secondSlash, extra;
        if (!(parser >> day >> firstSlash >> month >> secondSlash >> year) ||
            firstSlash != '/' || secondSlash != '/' || (parser >> extra)) {
            cout << "Nhập ngày theo dạng dd/mm/yyyy, ví dụ 15/03/2024.\n";
            continue;
        }
        try {
            const StaffDate date(day, month, year);
            if (StaffDate::today() < date) throw StaffException("Ngày vào làm không được ở tương lai");
            return date;
        } catch (const StaffException& error) {
            cout << error.what() << ". Nhập lại.\n";
        }
    }
}

double readMoney(const string& prompt, double minimum) {
    const double maximum = nextafter(static_cast<double>((numeric_limits<long long>::max)()), 0.0);
    return readNumber<double>(prompt, minimum, maximum);
}

double readBaseSalary() {
    return readMoney("Lương cơ bản (VND, ví dụ 7000000): ", 0.0);
}

StoreArea readArea() {
    cout << "Khu vực: 1. Truyện tranh | 2. Boardgame | 3. Tổng hợp\n";
    return static_cast<StoreArea>(readNumber<int>("Chọn khu vực: ", 1, 3) - 1);
}

Staff* readExistingStaff(StaffRoster& roster) {
    const string id = readLine("Mã nhân viên: ");
    Staff* staff = roster.findById(id);
    if (!staff) cout << "Không tìm thấy nhân viên có mã " << id << ".\n";
    return staff;
}

void inputStaff(StaffRoster& roster) {
    cout << "\n--- THÊM NHÂN VIÊN ---\n"
         << "1. Thu ngân (Cashier)\n2. Nhân viên kho (InventoryClerk)\n"
         << "3. Quản lý cửa hàng (StoreManager)\n4. Nhân viên bán hàng (SalesAssistant)\n0. Hủy\n";
    const int role = readNumber<int>("Chọn chức vụ: ", 0, 4);
    if (role == 0) return;

    const string name = readName();
    const string phone = readPhone();
    const StaffDate hireDate = readHireDate();
    const double salary = readBaseSalary();
    Staff* created = nullptr;
    switch (role) {
    case 1: {
        const int counter = readNumber<int>("Quầy làm việc (1-10): ", 1, CASHIER_MAX_COUNTER);
        cout << "Ca làm: 1. Sáng (7h-12h) | 2. Chiều (12h-17h) | 3. Tối (17h-22h)\n";
        const auto shift = static_cast<ShiftType>(readNumber<int>("Chọn ca: ", 1, 3) - 1);
        created = roster.hire<Cashier>(name, phone, hireDate, salary, counter, shift);
        break;
    }
    case 2:
        created = roster.hire<InventoryClerk>(name, phone, hireDate, salary, readArea());
        break;
    case 3:
        created = roster.hire<StoreManager>(name, phone, hireDate, salary);
        break;
    case 4: {
        const StoreArea area = readArea();
        const double target = readMoney("Chỉ tiêu doanh số tháng (VND, tối thiểu 1000000): ",
                                        SALES_MIN_TARGET);
        created = roster.hire<SalesAssistant>(name, phone, hireDate, salary, area, target);
        break;
    }
    default: return;
    }
    cout << "Đã thêm nhân viên: " << created->getId() << " | " << created->getName()
         << " | " << created->getRole() << '\n';
}

void searchStaff(StaffRoster& roster) {
    cout << "\nTìm theo: 1. Mã nhân viên | 2. Họ tên | 3. Chức vụ\n";
    const int choice = readNumber<int>("Chọn cách tìm: ", 1, 3);
    if (choice == 1) {
        if (const Staff* staff = readExistingStaff(roster)) cout << *staff;
        return;
    }
    const string keyword = readLine("Từ khóa: ");
    if (keyword.empty()) {
        cout << "Từ khóa không được để trống.\n";
        return;
    }
    const auto matches = choice == 2 ? roster.findByName(keyword) : roster.findByRole(keyword);
    cout << "Tìm thấy " << matches.size() << " nhân viên.\n";
    for (const Staff* staff : matches) cout << *staff << '\n';
}

void editStaff(StaffRoster& roster) {
    Staff* staff = readExistingStaff(roster);
    if (!staff) return;
    cout << "Đang sửa: " << staff->getName() << '\n'
         << "1. Họ tên | 2. Số điện thoại | 3. Lương cơ bản | 0. Hủy\n";
    switch (readNumber<int>("Chọn thông tin cần sửa: ", 0, 3)) {
    case 0: return;
    case 1: staff->setName(readName()); break;
    case 2: staff->setPhone(readPhone()); break;
    case 3: staff->setBaseSalary(readBaseSalary()); break;
    }
    cout << "Đã cập nhật nhân viên " << staff->getId() << ".\n";
}

void deleteStaff(StaffRoster& roster) {
    const Staff* staff = readExistingStaff(roster);
    if (!staff) return;
    const string id = staff->getId();
    cout << "Xóa " << id << " | " << staff->getName() << " khỏi danh sách?\n";
    if (readNumber<int>("1. Xác nhận xóa | 0. Hủy: ", 0, 1) == 0) return;
    if (roster.remove(id)) cout << "Đã xóa nhân viên " << id << ".\n";
}

void runMenu(StoreSystem& store) {
    StaffRoster& roster = store.staffRoster;
    for (;;) {
        cout << "\n========= PHÂN HỆ 2: QUẢN LÝ NHÂN VIÊN (" << roster.size() << " người) =========\n"
             << "1. Thêm nhân viên\n2. Xem danh sách nhân viên\n3. Tìm kiếm nhân viên\n"
             << "4. Sửa thông tin nhân viên\n5. Xóa nhân viên\n"
             << "6. Nạp nhanh 4 nhân viên mẫu (đủ 4 chức vụ)\n0. Quay lại Menu chính\n";
        try {
            switch (readNumber<int>("Lựa chọn (0-6): ", 0, 6)) {
            case 0: return;
            case 1: inputStaff(roster); break;
            case 2: roster.displayAll(); break;
            case 3: searchStaff(roster); break;
            case 4: editStaff(roster); break;
            case 5: deleteStaff(roster); break;
            case 6: {
                int added = store.loadSampleStaff();
                if (added > 0) cout << "Đã nạp " << added << " nhân viên mẫu!\n";
                else cout << "Danh sách nhân viên đã có dữ liệu.\n";
                break;
            }
            }
        } catch (const StaffException& error) {
            cout << "Không thực hiện được: " << error.what() << ".\n";
        }
    }
}

} // namespace staff_ui

// ----------------------------------------------------------------------------
// 7.3. PHÂN HỆ KHÁCH HÀNG (Customer & IRenewable)
// ----------------------------------------------------------------------------
namespace customer_ui {

const int MAX_KH = 200;

string toLowerCustomer(string s) {
    for (size_t i = 0; i < s.length(); i++)
        if (s[i] >= 'A' && s[i] <= 'Z') s[i] = static_cast<char>(s[i] + ('a' - 'A'));
    return s;
}

int inputInt(const string& label) {
    return unified_io::readIntRange(label, -1000000000, 1000000000);
}

Date inputDate(const string& label) {
    while (true) {
        string s = unified_io::readLineSafe(label + " (dd/mm/yyyy): ", false);
        for (size_t i = 0; i < s.length(); i++) {
            if (s[i] == '/' || s[i] == '-') s[i] = ' ';
        }
        stringstream ss(s);
        int d, m, y;
        char extra;
        if (ss >> d >> m >> y && !(ss >> extra) && Date::isValid(d, m, y)) {
            return Date(d, m, y);
        }
        cout << "Ngày không hợp lệ! Vui lòng nhập lại (VD: 12/12/2027).\n";
    }
}

int findIndexById(const vector<Customer*>& ds, const string& id) {
    for (size_t i = 0; i < ds.size(); i++)
        if (ds[i]->getCustomerId() == id) return static_cast<int>(i);
    return -1;
}

Customer* findById(const vector<Customer*>& ds, const string& id) {
    int idx = findIndexById(ds, id);
    return (idx != -1) ? ds[static_cast<size_t>(idx)] : nullptr;
}

void printInfo(const Customer* c, const Date& today) {
    c->display();
    int defPct = static_cast<int>(c->calculateDiscount(today) * 100 + 0.5);
    int nowPct = static_cast<int>(c->getFinalDiscount(today) * 100 + 0.5);
    cout << "Hạn mức: " << c->getRentalLimit(today) << " món"
         << " | Giảm mặc định: " << defPct << "%"
         << " | Giảm hôm nay: " << nowPct << "%";
    const IRenewable* r = dynamic_cast<const IRenewable*>(c);
    if (r != nullptr && r->isExpired(today))
        cout << " [HẾT HẠN THẺ/VIP]";
    cout << "\n";
}

Customer* inputCustomer(const vector<Customer*>& ds, const Date& today) {
    cout << "\n1.Khách thường  2.HSSV  3.VIP  4.Quán Cafe  5.CLB  6.Sự kiện\n";
    int type = unified_io::readIntRange("Chọn loại (1-6): ", 1, 6);

    string id;
    do {
        id = unified_io::readLineSafe("Mã KH: ", false);
        if (findById(ds, id) != nullptr) cout << "Mã đã tồn tại!\n";
    } while (findById(ds, id) != nullptr);

    string name, gen, org;
    Date dob;
    if (type <= 3) {
        name = unified_io::readLineSafe("Họ tên: ", false);
        dob = inputDate("Ngày sinh");
        gen = unified_io::readLineSafe("Giới tính: ", false);
    } else {
        org = unified_io::readLineSafe("Tên tổ chức: ", false);
    }

    string phone = unified_io::readLineSafe("SĐT: ", false);
    string email = unified_io::readLineSafe("Email: ", true);
    string addr = unified_io::readLineSafe("Địa chỉ: ", true);

    Customer* obj = nullptr;
    if (type == 1) {
        obj = new RegularCustomer(id, phone, email, name, dob, gen, addr, 0);
    } else if (type == 2) {
        string sId = unified_io::readLineSafe("MSSV: ", false);
        string school = unified_io::readLineSafe("Trường: ", false);
        obj = new StudentCustomer(id, phone, email, name, dob, gen, addr, sId, school, inputDate("Hạn thẻ"), 0);
    } else if (type == 3) {
        Date exp = inputDate("Hạn VIP");
        double fee = unified_io::readDoubleMin("Phí VIP: ", 0);
        obj = new VIPCustomer(id, phone, email, name, dob, gen, addr, exp, fee, 0);
    } else if (type == 4) {
        int months = unified_io::readIntRange("Số tháng hợp đồng: ", 1, 120);
        obj = new CafePartnerCustomer(id, phone, email, org, addr, months, 0);
    } else if (type == 5) {
        string cType = unified_io::readLineSafe("Loại CLB: ", false);
        int mem = unified_io::readIntRange("Số thành viên: ", 1, 10000);
        obj = new ClubCustomer(id, phone, email, org, addr, cType, mem, 0);
    } else {
        string eName = unified_io::readLineSafe("Tên sự kiện: ", false);
        int days = unified_io::readIntRange("Số ngày: ", 1, 365);
        obj = new EventPartnerCustomer(id, phone, email, org, addr, eName, days, 0);
    }

    int borrowed = unified_io::readIntRange(
        "Đang mượn (0 nếu là khách mới, tối đa " + to_string(obj->getRentalLimit(today)) + " món): ",
        0, 10000);
    if (borrowed > 0) {
        if (!obj->borrowItems(borrowed, today)) {
            cout << "Số món mượn ban đầu vượt hạn mức (" << obj->getRentalLimit(today)
                 << " món) -> Đặt mặc định là 0 món!\n";
        }
    }
    return obj;
}

void editCustomer(vector<Customer*>& ds, const Date& today) {
    string id = unified_io::readLineSafe("Nhập mã KH cần sửa: ", false);
    Customer* c = findById(ds, id);
    if (c == nullptr) { cout << "Không tìm thấy khách hàng!\n"; return; }

    printInfo(c, today);
    cout << "1. Sửa SĐT   2. Sửa Email   3. Sửa Địa chỉ   4. Gia hạn thẻ HSSV / VIP\n";
    int opt = unified_io::readIntRange("Chọn (1-4): ", 1, 4);

    if (opt == 1) {
        string val = unified_io::readLineSafe("SĐT mới: ", true);
        if (!val.empty()) { c->setPhone(val); cout << "Đã cập nhật SĐT!\n"; }
        else cout << "SĐT trống, không thay đổi!\n";
    } else if (opt == 2) {
        string val = unified_io::readLineSafe("Email mới: ", true);
        if (!val.empty()) { c->setEmail(val); cout << "Đã cập nhật Email!\n"; }
        else cout << "Email trống, không thay đổi!\n";
    } else if (opt == 3) {
        string val = unified_io::readLineSafe("Địa chỉ mới: ", true);
        if (!val.empty()) { c->setAddress(val); cout << "Đã cập nhật Địa chỉ!\n"; }
        else cout << "Địa chỉ trống, không thay đổi!\n";
    } else if (opt == 4) {
        IRenewable* r = dynamic_cast<IRenewable*>(c);
        if (r == nullptr) {
            cout << "Loại khách hàng này không có thẻ / gói VIP để gia hạn!\n";
            return;
        }
        cout << "Hạn hiện tại: " << r->getExpiryDate().toString() << "\n";
        Date newExp = inputDate("Nhập ngày hết hạn mới");
        if (r->renewExpiry(newExp)) cout << "Gia hạn thành công!\n";
        else cout << "Ngày gia hạn mới phải sau hạn hiện tại!\n";
    }
}

void deleteCustomer(vector<Customer*>& ds) {
    string id = unified_io::readLineSafe("Nhập mã KH cần xóa: ", false);
    int idx = findIndexById(ds, id);
    if (idx == -1) { cout << "Không tìm thấy khách hàng!\n"; return; }

    if (ds[static_cast<size_t>(idx)]->getCurrentBorrowedCount() > 0) {
        cout << "Không thể xóa! Khách này vẫn đang mượn "
             << ds[static_cast<size_t>(idx)]->getCurrentBorrowedCount() << " món đồ chưa trả.\n";
        return;
    }
    delete ds[static_cast<size_t>(idx)];
    ds.erase(ds.begin() + idx);
    cout << "Đã xóa khách hàng " << id << "!\n";
}

void filterCustomers(const vector<Customer*>& ds, const Date& today) {
    cout << "1. Khách đang mượn đồ (> 0 món)   2. Khách hết hạn thẻ HSSV / VIP\n";
    int opt = unified_io::readIntRange("Chọn (1-2): ", 1, 2);
    int found = 0;
    for (Customer* c : ds) {
        const IRenewable* r = dynamic_cast<const IRenewable*>(c);
        if (opt == 1 && c->getCurrentBorrowedCount() > 0) {
            printInfo(c, today);
            found++;
        } else if (opt == 2 && r != nullptr && r->isExpired(today)) {
            printInfo(c, today);
            found++;
        }
    }
    if (found == 0) cout << "Không có khách hàng nào phù hợp điều kiện lọc!\n";
}

void runMenu(StoreSystem& store) {
    vector<Customer*>& ds = store.customers;
    Date& today = store.today;

    for (;;) {
        cout << "\n===== PHÂN HỆ 3: QUẢN LÝ KHÁCH HÀNG (" << today.toString()
             << " | Tổng: " << Customer::getTotalCustomers() << ") =====\n";
        cout << "1. Thêm KH      2. Nạp mẫu       3. Xem DS        4. Tìm theo tên\n";
        cout << "5. Sửa/Gia hạn  6. Xóa KH        7. Thuê đồ       8. Trả đồ\n";
        cout << "9. Lọc KH       10. Đổi ngày     0. Quay lại Menu chính\n";
        int choice = unified_io::readIntRange("Chọn (0-10): ", 0, 10);
        if (choice == 0) return;

        if (choice == 1) {
            if (static_cast<int>(ds.size()) >= MAX_KH) {
                cout << "Danh sách đã đầy (tối đa " << MAX_KH << " khách hàng)!\n";
            } else {
                ds.push_back(inputCustomer(ds, today));
                cout << "Đã thêm khách hàng thành công!\n";
            }
        } else if (choice == 2) {
            int added = store.loadSampleCustomers();
            cout << "Đã nạp thêm " << added << " khách hàng mẫu!\n";
        } else if (choice == 3) {
            if (ds.empty()) cout << "Danh sách khách hàng đang trống!\n";
            else for (Customer* c : ds) printInfo(c, today);
        } else if (choice == 4) {
            string key = unified_io::readLineSafe("Nhập tên cần tìm: ", false);
            int found = 0;
            for (Customer* c : ds) {
                if (toLowerCustomer(c->getName()).find(toLowerCustomer(key)) != string::npos) {
                    printInfo(c, today);
                    found++;
                }
            }
            if (found == 0) cout << "Không tìm thấy!\n";
        } else if (choice == 5) {
            editCustomer(ds, today);
        } else if (choice == 6) {
            deleteCustomer(ds);
        } else if (choice == 7 || choice == 8) {
            string id = unified_io::readLineSafe("Mã KH: ", false);
            Customer* c = findById(ds, id);
            if (!c) { cout << "Không tìm thấy!\n"; continue; }
            int qty = unified_io::readIntRange("Số lượng: ", 1, 1000);
            bool ok = (choice == 7) ? c->borrowItems(qty, today) : c->returnItems(qty);
            if (ok) cout << "Cập nhật số lượng mượn thành công!\n";
            else cout << "Thất bại (số lượng không hợp lệ / vượt hạn mức)!\n";
        } else if (choice == 9) {
            filterCustomers(ds, today);
        } else if (choice == 10) {
            today = inputDate("Ngày mới");
            cout << "Đã đổi ngày hiện tại sang " << today.toString() << "!\n";
        }
    }
}

} // namespace customer_ui

// ----------------------------------------------------------------------------
// 7.4. PHÂN HỆ ĐÁNH GIÁ & PHẢN HỒI (Feedback & RewardSystem & FeedbackManager)
// ----------------------------------------------------------------------------
namespace feedback_ui {

string readLine(const string& prompt, bool allowEmpty = false) {
    return unified_io::readLineSafe(prompt, allowEmpty);
}

int readInt(const string& prompt, int minVal, int maxVal) {
    return unified_io::readIntRange(prompt, minVal, maxVal);
}

bool readBool(const string& prompt) {
    return readInt(prompt + " (1 = Co, 0 = Khong): ", 0, 1) == 1;
}

FeedbackInfo inputBaseInfo(const string& defaultReviewer = "", const string& defaultTarget = "", const string& defaultId = "") {
    string id = defaultId.empty() ? readLine("Ma danh gia (vd: FB01): ") : defaultId;
    string reviewer = defaultReviewer.empty() ? readLine("Ten khach hang: ") : defaultReviewer;
    string target = defaultTarget.empty() ? readLine("Ten san pham / Chi nhanh / Dich vu: ") : defaultTarget;
    int rating = readInt("Danh gia tong quan (1-5 sao): ", 1, 5);
    string comment = readLine("Binh luan (Enter de bo qua): ", true);
    return FeedbackInfo{id, reviewer, target, rating, comment};
}

void menuAddFeedback(FeedbackManager& manager) {
    cout << "\n--- CHON LOAI DANH GIA (8 LOAI NGHIEP VU TAI CUA HANG) ---\n";
    cout << "1. Mua truyen tranh (Comic Purchase)\n";
    cout << "2. Thue truyen tranh (Comic Rental - nhanh Rental)\n";
    cout << "3. Thue Board Game (Board Game Rental - nhanh Rental)\n";
    cout << "4. Thu mua truyen cu (Buyback)\n";
    cout << "5. Choi tai ban / Cafe (Table Session - nhanh Service)\n";
    cout << "6. Goi Hoi vien / The thanh vien (Membership - nhanh Service)\n";
    cout << "7. Do uong & Snack tai quay Cafe (Cafe Drink - nhanh Service)\n";
    cout << "8. Ho tro doi tra / khieu nai tai quay (Support - nhanh Service)\n";
    cout << "0. Quay lai\n";

    int type = readInt("Chon loai (0-8): ", 0, 8);
    if (type == 0) return;

    try {
        FeedbackInfo info = inputBaseInfo();
        Feedback* fb = nullptr;

        if (type == 1) {
            int printQ = readInt("Diem chat luong in (1-5): ", 1, 5);
            int packQ = readInt("Diem dong goi (1-5): ", 1, 5);
            int storyQ = readInt("Diem noi dung truyen (1-5): ", 1, 5);
            bool collector = readBool("Co phai ban suu tam (Collector)?");
            fb = new ComicPurchaseFeedback(info, printQ, packQ, storyQ, collector);
        } else if (type == 2) {
            int days = readInt("So ngay thue (1-365): ", 1, 365);
            bool enough = readBool("Thoi gian thue co du doc khong?");
            int cond = readInt("Diem tinh trang sach (1-5): ", 1, 5);
            bool damaged = readBool("Co bao cao sach bi rach/hong khong?");
            string note = damaged ? readLine("Mo ta tinh trang hong: ") : "";
            fb = new ComicRentalFeedback(info, days, enough, cond, damaged, note);
        } else if (type == 3) {
            int days = readInt("So ngay thue (1-365): ", 1, 365);
            bool enough = readBool("Thoi gian thue co du choi khong?");
            int completeQ = readInt("Diem do day du linh kien (1-5): ", 1, 5);
            int ruleQ = readInt("Diem luat choi de hieu (1-5): ", 1, 5);
            string missing = readLine("Linh kien bi thieu (Enter neu du): ", true);
            fb = new BoardGameRentalFeedback(info, days, enough, completeQ, ruleQ, missing);
        } else if (type == 4) {
            string kind = readLine("Loai do ban lai (vd: Comic Set): ");
            int priceQ = readInt("Diem gia thu mua hop ly (1-5): ", 1, 5);
            int staffQ = readInt("Diem thai do nhan vien (1-5): ", 1, 5);
            bool sellAgain = readBool("Khach co muon ban lai lan sau khong?");
            fb = new BuybackFeedback(info, kind, priceQ, staffQ, sellAgain);
        } else if (type == 5) {
            string tableCode = readLine("Ma so ban (vd: B04): ");
            int gmQ = readInt("Diem Game Master huong dan (1-5): ", 1, 5);
            int ambienceQ = readInt("Diem khong gian quan (1-5): ", 1, 5);
            int waitMin = readInt("Thoi gian cho ban (phut): ", 0, 300);
            fb = new TableSessionFeedback(info, tableCode, gmQ, ambienceQ, waitMin);
        } else if (type == 6) {
            string tier = readLine("Hang the hoi vien (vd: Thang / Quy / VIP): ");
            int staffQ = readInt("Diem thai do nhan vien lam the (1-5): ", 1, 5);
            int waitMin = readInt("Thoi gian cho kich hoat the (phut): ", 0, 180);
            int benefitQ = readInt("Diem hai long quyen loi uu dai (1-5): ", 1, 5);
            bool renew = readBool("Khach co muon gia han the ky sau khong?");
            fb = new MembershipFeedback(info, staffQ, waitMin, tier, benefitQ, renew);
        } else if (type == 7) {
            string item = readLine("Ten mon nuoc / snack (vd: Tra dao cam sa): ");
            int staffQ = readInt("Diem thai do phuc vu / pha che (1-5): ", 1, 5);
            int waitMin = readInt("Thoi gian cho ra mon (phut): ", 0, 120);
            int tasteQ = readInt("Diem huong vi do uong/snack (1-5): ", 1, 5);
            int priceQ = readInt("Diem gia ca hop ly (1-5): ", 1, 5);
            fb = new CafeDrinkFeedback(info, staffQ, waitMin, item, tasteQ, priceQ);
        } else if (type == 8) {
            string issue = readLine("Loai ho tro (vd: Doi truyen loi / Bu linh kien): ");
            int staffQ = readInt("Diem thai do nhan vien xu ly (1-5): ", 1, 5);
            int waitMin = readInt("Thoi gian cho giai quyet (phut): ", 0, 180);
            int fairQ = readInt("Diem muc do xu ly thoa dang (1-5): ", 1, 5);
            bool resolved = readBool("Co giai quyet xong ngay tai quay khong?");
            fb = new SupportFeedback(info, staffQ, waitMin, issue, fairQ, resolved);
        }

        if (manager.addFeedback(fb)) {
            cout << "=> Da them danh gia thanh cong! (Thuong +" << fb->calculateRewardPoints() << " diem)\n";
        }
    } catch (const FeedbackException& e) {
        cout << "=> [NGOAI LE FEEDBACK] " << e.what() << "\n";
    } catch (const exception& e) {
        cout << "=> [NGOAI LE] " << e.what() << "\n";
    }
}

void menuInteractFeedback(FeedbackManager& manager) {
    string id = readLine("Nhap ma danh gia can tim: ");
    Feedback* fb = manager.findById(id);
    if (fb == nullptr) {
        cout << "=> Khong tim thay danh gia ma #" << id << ".\n";
        return;
    }

    cout << "\n";
    fb->display();
    cout << "\n1. Cua hang phan hoi binh luan\n";
    cout << "2. Danh dau da giai quyet su co (Resolve)\n";
    cout << "3. Binh chon danh gia huu ich (+1 vote)\n";
    cout << "4. Sua noi dung binh luan (Update)\n";
    cout << "5. Xoa danh gia nay (Chuyen vao Thung rac de co the Hoan tac)\n";
    cout << "0. Quay lai\n";

    int sub = readInt("Chon thao tac (0-5): ", 0, 5);
    try {
        if (sub == 1) {
            string reply = readLine("Nhap noi dung phan hoi cua cua hang: ");
            fb->replyByStore(reply);
            cout << "=> Da luu phan hoi!\n";
        } else if (sub == 2) {
            string note = readLine("Nhap ghi chu ket qua xu ly: ");
            if (manager.resolveFeedback(id, note)) cout << "=> Da dong su co thanh cong!\n";
            else cout << "=> Khong the dong (danh gia nay da duoc giai quyet truoc do).\n";
        } else if (sub == 3) {
            fb->markHelpful();
            cout << "=> Da tang vote! Hien tai co " << fb->getHelpfulVotes() << " vote(s).\n";
        } else if (sub == 4) {
            string newComment = readLine("Nhap noi dung binh luan moi: ");
            fb->setComment(newComment);
            cout << "=> Da cap nhat binh luan!\n";
        } else if (sub == 5) {
            if (manager.removeFeedback(id)) {
                cout << "=> Da chuyen danh gia #" << id
                     << " vao Thung rac (chon muc 12 de Hoan tac neu xoa nham).\n";
            }
        }
    } catch (const exception& e) {
        cout << "=> [NGOAI LE] " << e.what() << "\n";
    }
}

void menuSearchAndFilter(const FeedbackManager& manager) {
    cout << "\n--- TIM KIEM & LOC DANH GIA ---\n";
    cout << "1. Tim theo ten san pham / chi nhanh (+ tinh diem TB rieng)\n";
    cout << "2. Loc theo loai danh gia (8 loai)\n";
    cout << "3. Loc cac danh gia diem thap (<= 2.5/5.00)\n";
    cout << "0. Quay lai\n";

    int sub = readInt("Chon kieu loc (0-3): ", 0, 3);
    if (sub == 1) {
        string kw = readLine("Nhap ten san pham/chi nhanh can tim (vd: Catan): ");
        cout << "\n";
        manager.displayByTarget(kw);
    } else if (sub == 2) {
        cout << "  1=COMIC_PURCHASE | 2=COMIC_RENTAL | 3=BG_RENTAL  | 4=BUYBACK\n";
        cout << "  5=TABLE_SESSION  | 6=MEMBERSHIP   | 7=CAFE_DRINK | 8=SUPPORT\n";
        int t = readInt("Chon loai (1-8): ", 1, 8);
        const string tags[] = {"", "COMIC_PURCHASE", "COMIC_RENTAL", "BG_RENTAL",
                               "BUYBACK", "TABLE_SESSION", "MEMBERSHIP", "CAFE_DRINK", "SUPPORT"};
        cout << "\n";
        manager.displayByTag(tags[t]);
    } else if (sub == 3) {
        cout << "\n";
        manager.displayLowRated(2.5);
    }
}

void menuTrashManager(FeedbackManager& manager) {
    cout << "\n--- THUNG RAC & HOAN TAC XOA (Dang co " << manager.getTrashCount() << " muc) ---\n";
    cout << "1. Hoan tac xoa gan nhat (Undo Delete)\n";
    cout << "2. Don sach thung rac (Xoa vinh vien & giai phong bo nho)\n";
    cout << "0. Quay lai\n";

    int sub = readInt("Chon thao tac (0-2): ", 0, 2);
    try {
        if (sub == 1) {
            if (manager.undoLastDelete()) cout << "=> Da khoi phuc thanh cong danh gia vua xoa gan nhat!\n";
            else cout << "=> Thung rac dang rong, khong co gi de hoan tac.\n";
        } else if (sub == 2) {
            int freed = manager.emptyTrash();
            cout << "=> Da xoa vinh vien " << freed << " danh gia trong thung rac.\n";
        }
    } catch (const exception& e) {
        cout << "=> [NGOAI LE] " << e.what() << "\n";
    }
}

void runMenu(StoreSystem& store) {
    FeedbackManager& manager = store.feedbackManager;
    const string dataFile = "feedback_data.txt";
    const string csvFile = "feedback_report.csv";

    for (;;) {
        cout << "\n========= PHÂN HỆ 4: QUẢN LÝ ĐÁNH GIÁ (" << manager.getTotalCount() << " mục) =========\n";
        cout << "1.  Them danh gia moi (8 loai nghiep vu tai quan)\n";
        cout << "2.  Hien thi tat ca danh gia\n";
        cout << "3.  Tim theo ma ID (Phan hoi / Xu ly / Vote / Sua / Xoa)\n";
        cout << "4.  Tim kiem & Loc da tieu chi (Theo ten / Loai / Diem thap)\n";
        cout << "5.  Xem danh sach su co can xu ly gap\n";
        cout << "6.  Bang xep hang san pham & Top danh gia huu ich\n";
        cout << "7.  Xem bao cao tong quan & Bieu do phan bo sao (1*-5*)\n";
        cout << "8.  Luu / Doc file du lieu (" << dataFile << ")\n";
        cout << "9.  Xuat bao cao ra file Excel (" << csvFile << ")\n";
        cout << "10. Bang tich diem thuong & Quy doi Voucher khach hang\n";
        cout << "11. Phat hien danh gia bat thuong / Chong Spam\n";
        cout << "12. Thung rac & Hoan tac xoa (Undo) [" << manager.getTrashCount() << " muc]\n";
        cout << "13. Nap nhanh 9 du lieu mau (du 8 loai de demo)\n";
        cout << "0.  Quay lai Menu chinh\n";
        cout << "=================================================================\n";

        int choice = readInt("Nhap lua chon cua ban (0-13): ", 0, 13);
        if (choice == 0) return;
        else if (choice == 1) menuAddFeedback(manager);
        else if (choice == 2) { cout << "\n"; manager.displayAll(); }
        else if (choice == 3) menuInteractFeedback(manager);
        else if (choice == 4) menuSearchAndFilter(manager);
        else if (choice == 5) { cout << "\n"; manager.displayUrgentIssues(); }
        else if (choice == 6) {
            cout << "\n"; manager.displayTargetRanking();
            cout << "\n"; manager.displayTopHelpful(3);
        } else if (choice == 7) { cout << "\n"; manager.displaySummaryReport(); }
        else if (choice == 8) {
            int sub = readInt("1 = Luu file | 2 = Doc file | 0 = Huy: ", 0, 2);
            if (sub == 1) {
                cout << (manager.saveToFile(dataFile)
                             ? "=> Da luu du lieu thanh cong!\n"
                             : "=> Loi: Khong mo duoc file de ghi.\n");
            } else if (sub == 2) {
                int loaded = manager.loadFromFile(dataFile);
                if (loaded >= 0) cout << "=> Da nap thanh cong " << loaded << " danh gia tu file.\n";
                else cout << "=> Loi: Khong tim thay file " << dataFile << ".\n";
            }
        } else if (choice == 9) {
            if (manager.exportToCSV(csvFile))
                cout << "=> Da xuat bao cao ra file '" << csvFile << "'!\n";
            else
                cout << "=> Loi: Khong the tao file CSV.\n";
        } else if (choice == 10) { cout << "\n"; manager.displayRewardBoard(); }
        else if (choice == 11) { cout << "\n"; manager.displaySuspiciousFeedbacks(); }
        else if (choice == 12) menuTrashManager(manager);
        else if (choice == 13) {
            int added = store.loadSampleFeedbacks();
            cout << "=> Da nap thanh cong " << added << " danh gia mau (bo qua ma da ton tai).\n";
        }
    }
}

} // namespace feedback_ui

// ----------------------------------------------------------------------------
// 7.5. PHÂN HỆ TÍNH PHÍ & THANH TOÁN ĐỘC LẬP TỪ CSV (FeeCalculator & Payment)
// ----------------------------------------------------------------------------
namespace payment_ui {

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
    int duration = 0;
    double rentalFee = 0.0;
    int lateDays = 0;
    DamageLevel damageLevel = NO_DAMAGE;
    double lateFee = 0.0;
    double damageFee = 0.0;
};

double toDouble(const string& value) {
    if (value.empty()) return 0;
    try { return stod(value); } catch (...) { return 0; }
}

int toInt(const string& value) {
    if (value.empty()) return 0;
    try { return stoi(value); } catch (...) { return 0; }
}

vector<ProductRecord> readProductsFromCSV(const string& fileName, bool isComic) {
    vector<ProductRecord> products;
    ifstream file(fileName.c_str());
    if (!file.is_open()) return products;

    string line;
    if (!getline(file, line)) return products;

    vector<string> headers = unified_io::splitCSVLineUnified(line);
    map<string, size_t> column;
    for (size_t i = 0; i < headers.size(); ++i) {
        if (i == 0 && headers[i].size() >= 3 &&
            static_cast<unsigned char>(headers[i][0]) == 0xEF &&
            static_cast<unsigned char>(headers[i][1]) == 0xBB &&
            static_cast<unsigned char>(headers[i][2]) == 0xBF) {
            headers[i] = headers[i].substr(3);
        }
        column[unified_io::trimStr(headers[i])] = i;
    }

    while (getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;

        vector<string> values = unified_io::splitCSVLineUnified(line);
        auto getValue = [&](const string& key) -> string {
            auto it = column.find(key);
            if (it == column.end() || it->second >= values.size()) return "";
            return unified_io::trimStr(values[it->second]);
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

int findProductByID(const vector<ProductRecord>& products, const string& id) {
    for (size_t i = 0; i < products.size(); ++i) {
        if (products[i].id == id) return static_cast<int>(i);
    }
    return -1;
}

void showProducts(const vector<ProductRecord>& products, bool isComic, size_t maxRows = 25) {
    cout << "\n================ DANH SACH " << (isComic ? "TRUYEN TRANH" : "BOARD GAME")
         << " CO THE THUE (" << products.size() << " SP) ================\n";
    cout << left << setw(12) << "Ma SP"
         << setw(44) << "Ten san pham"
         << right << setw(15) << "Gia thue"
         << setw(12) << "So luong" << "\n";
    cout << string(83, '-') << "\n";

    size_t shown = 0;
    for (const auto& p : products) {
        if (shown >= maxRows) break;
        cout << left << setw(12) << p.id
             << setw(44) << p.name.substr(0, 42)
             << right << setw(15) << fixed << setprecision(0) << p.rentalPrice
             << setw(12) << p.quantity << "\n";
        ++shown;
    }
    if (products.size() > shown) {
        cout << "... (Dang hien thi " << shown << "/" << products.size()
             << " SP dau tien; ban co the nhap bat ky Ma SP nao co trong file CSV)\n";
    }
    cout << "Don vi gia thue: " << (isComic ? "VND/thang" : "VND/gio") << "\n";
}

// Hàm thanh toán đa hình dùng chung cho cả Phân hệ 5 và Luồng liên kết
Payment* executePaymentFlow(
    double amountToPay,
    const string& paymentTitle,
    const string& defaultPaymentID = "",
    const string& defaultTransactionID = "",
    const string& defaultDate = "",
    const string& defaultStaffID = "",
    const string& defaultCashierName = "",
    string* outMethodName = nullptr
) {
    cout << fixed << setprecision(0);
    cout << "\n--- " << paymentTitle << " (" << unified_io::formatVND(amountToPay) << ") ---\n";
    cout << "1. Tien mat tai quay (CashAtCounter)\n";
    cout << "2. Chuyen khoan bang QR (QRBankTransfer)\n";
    cout << "3. Quet the tin dung POS (CreditCardPayment)\n";
    cout << "4. Vi dien tu MoMo (MomoPayment)\n";
    cout << "5. Vi dien tu ZaloPay (ZaloPayPayment)\n";
    int paymentChoice = unified_io::readIntRange("Chon phuong thuc thanh toan (1-5): ", 1, 5);

    string paymentID = defaultPaymentID;
    if (paymentID.empty()) {
        paymentID = unified_io::readLineSafe("Nhap ma thanh toan (VD: PM01): ");
    } else {
        cout << "  Ma thanh toan tu dong: " << paymentID << "\n";
    }

    string transactionID = defaultTransactionID;
    if (transactionID.empty()) {
        transactionID = unified_io::readLineSafe("Nhap ma giao dich (VD: TX01): ");
    } else {
        cout << "  Ma giao dich tu dong: " << transactionID << "\n";
    }

    string paymentDate = defaultDate;
    if (paymentDate.empty()) {
        paymentDate = unified_io::readLineSafe("Nhap ngay thanh toan (VD: 29/12/2026): ");
    } else {
        cout << "  Ngay thanh toan: " << paymentDate << "\n";
    }

    Payment* payment = nullptr;

    if (paymentChoice == 1) {
        if (outMethodName) *outMethodName = "Tien mat tai quay";
        double received = unified_io::readDoubleMin("Nhap so tien khach dua (VND): ", 0);
        string counterID = unified_io::readLineSafe("Nhap ma quay (VD: Q01): ");
        string staffID = defaultStaffID.empty()
            ? unified_io::readLineSafe("Nhap ma nhan vien: ")
            : defaultStaffID;
        string cashierName = defaultCashierName.empty()
            ? unified_io::readLineSafe("Nhap ten thu ngan: ")
            : defaultCashierName;
        if (!defaultStaffID.empty()) {
            cout << "  [Lien ket NV] Thu ngan: " << cashierName << " (" << staffID << ")\n";
        }
        payment = new CashAtCounter(paymentID, transactionID, amountToPay,
                                    received, counterID, staffID, cashierName);
    } else if (paymentChoice == 2) {
        if (outMethodName) *outMethodName = "Chuyen khoan QR";
        string bankName = unified_io::readLineSafe("Nhap ten ngan hang (VD: Vietcombank): ");
        string reference = unified_io::readLineSafe("Nhap ma tham chieu giao dich: ");
        string account = unified_io::readLineSafe("Nhap so tai khoan: ");
        string content = unified_io::readLineSafe("Nhap noi dung chuyen khoan: ");
        QRBankTransfer* qrPayment = new QRBankTransfer(
            paymentID, transactionID, amountToPay, bankName, reference, account, "", content);
        string autoQR = qrPayment->generateQRCode();
        cout << "  -> Ma QR tu dong sinh: " << autoQR << "\n";
        payment = qrPayment;
    } else if (paymentChoice == 3) {
        if (outMethodName) *outMethodName = "The tin dung POS";
        string bankName = unified_io::readLineSafe("Nhap ngan hang phat hanh the: ");
        string reference = unified_io::readLineSafe("Nhap ma tham chieu / hoa don POS: ");
        string holder = unified_io::readLineSafe("Nhap ten chu the (VD: NGUYEN VAN A): ");
        string last4 = unified_io::readLineSafe("Nhap 4 so cuoi cua the: ");
        string cardType = unified_io::readLineSafe("Nhap loai the (Visa/MasterCard/JCB): ");
        string posID = unified_io::readLineSafe("Nhap ma may POS (VD: POS01): ");
        payment = new CreditCardPayment(paymentID, transactionID, amountToPay,
                                        bankName, reference, holder, last4, cardType, posID);
    } else if (paymentChoice == 4) {
        if (outMethodName) *outMethodName = "Vi MoMo";
        string account = unified_io::readLineSafe("Nhap tai khoan MoMo: ");
        string code = unified_io::readLineSafe("Nhap ma giao dich MoMo: ");
        payment = new MomoPayment(paymentID, transactionID, amountToPay, account, code);
    } else if (paymentChoice == 5) {
        if (outMethodName) *outMethodName = "Vi ZaloPay";
        string account = unified_io::readLineSafe("Nhap tai khoan ZaloPay: ");
        string code = unified_io::readLineSafe("Nhap ma giao dich ZaloPay: ");
        payment = new ZaloPayPayment(paymentID, transactionID, amountToPay, account, code);
    }

    if (payment != nullptr) {
        payment->setPaymentDate(paymentDate);
        PaymentResult result = payment->processPayment();
        cout << "\nKet qua: " << result.message << "\n";
        payment->displayPayment();
    }
    return payment;
}

void runStandaloneCSVFlow(StoreSystem& store) {
    cout << fixed << setprecision(0);
    cout << "\n====================================================\n";
    cout << "  PHÂN HỆ 5: TÍNH PHÍ & THANH TOÁN ĐỘC LẬP (CSV)\n";
    cout << "====================================================\n";

    string comicPath = store.resolveCSVPath("comic_books.csv");
    string bgPath = store.resolveCSVPath("board_games.csv");

    vector<ProductRecord> comicList = comicPath.empty() ? vector<ProductRecord>{}
        : getRentableProducts(readProductsFromCSV(comicPath, true));
    vector<ProductRecord> boardGameList = bgPath.empty() ? vector<ProductRecord>{}
        : getRentableProducts(readProductsFromCSV(bgPath, false));

    if (comicList.empty() && boardGameList.empty()) {
        cout << "Khong tim thay comic_books.csv va board_games.csv de chay luong CSV doc lap.\n";
        cout << "Meo: Ban co the dung Chuc nang 1 (Luong lien ket) de dung du lieu kho truc tiep!\n";
        return;
    }

    vector<RentalItem> cart;
    bool addingMore = true;

    while (addingMore) {
        cout << "\n--- CHON LOAI SAN PHAM MUON THUE ---\n";
        cout << "1. Truyen tranh\n2. Board game\n0. Huy phien nay\n";
        int productType = unified_io::readIntRange("Lua chon cua ban (0-2): ", 0, 2);
        if (productType == 0) {
            if (cart.empty()) return;
            break;
        }
        bool isComic = (productType == 1);
        vector<ProductRecord>& currentList = isComic ? comicList : boardGameList;
        if (currentList.empty()) {
            cout << "Hien khong co san pham loai nay de cho thue.\n";
            continue;
        }

        showProducts(currentList, isComic);
        string selectedID = unified_io::readLineSafe("Nhap ma san pham muon thue (hoac 0 de bo qua): ");
        if (selectedID == "0") continue;
        int idx = findProductByID(currentList, selectedID);
        while (idx == -1) {
            cout << "Ma san pham khong ton tai hoac het hang.\n";
            selectedID = unified_io::readLineSafe("Vui long nhap lai ma san pham (hoac 0 de bo qua): ");
            if (selectedID == "0") break;
            idx = findProductByID(currentList, selectedID);
        }
        if (idx == -1) continue;

        ProductRecord chosen = currentList[static_cast<size_t>(idx)];
        int duration = 0;
        double rentalFee = 0.0;

        if (isComic) {
            duration = unified_io::readIntRange("Nhap so thang thue (1-120): ", 1, 120);
            ComicRentalFeeCalculator calc(
                chosen.rentalPrice, chosen.lateFeePerDay,
                chosen.damageFeeMinor, chosen.damageFeeMajor, duration, 0.08);
            rentalFee = calc.calculateRentalFee();
        } else {
            duration = unified_io::readIntRange("Nhap so gio thue (1-720): ", 1, 720);
            BoardGameRentalFeeCalculator calc(
                chosen.rentalPrice, chosen.lateFeePerDay,
                chosen.damageFeeMinor, chosen.damageFeeMajor, duration, 0.08);
            rentalFee = calc.calculateRentalFee();
        }

        cart.push_back(RentalItem{chosen, duration, rentalFee, 0, NO_DAMAGE, 0, 0});
        currentList[static_cast<size_t>(idx)].quantity -= 1;
        cout << "-> Da them \"" << chosen.name << "\" vao gio (" << rentalFee << " VND).\n";
        addingMore = unified_io::readYesNo("Khach co muon thue them san pham khac? (Y/N): ");
    }

    if (cart.empty()) return;

    FeeCalculator feeHelper(0.08);
    double totalRentalSubtotal = 0.0;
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

    Payment* initialPayment = executePaymentFlow(rentalFinalPayable, "THANH TOAN TIEN THUE");
    if (initialPayment == nullptr || initialPayment->getStatus() != PAID) {
        cout << "\nGiao dich thue chua duoc thanh toan.\n";
        delete initialPayment;
        return;
    }

    if (unified_io::readYesNo("\nKhach co muon huy don va hoan tien ngay khong? (Y/N): ")) {
        double deduction = unified_io::readDoubleMin("Nhap khoan phi khau tru (0 neu hoan 100%): ", 0);
        double refundVal = feeHelper.calculateRefundAmount(initialPayment->getTotalAmount(), deduction);
        PaymentResult rf = initialPayment->refundPayment();
        cout << rf.message << " So tien hoan lai: " << refundVal << " VND.\n";
        initialPayment->displayPayment();
        store.payments.push_back(initialPayment);
        return;
    }
    store.payments.push_back(initialPayment);

    cout << "\n====================================================\n";
    cout << "           GIAI DOAN TRA SAN PHAM\n";
    cout << "====================================================\n";

    double totalPenaltySubtotal = 0.0;
    for (size_t i = 0; i < cart.size(); ++i) {
        RentalItem& item = cart[i];
        cout << "\n[" << i + 1 << "/" << cart.size() << "] Kiem tra san pham: "
             << item.product.name << " (" << item.product.id << ")\n";
        item.lateDays = unified_io::readIntRange("  Nhap so ngay tre han (0 neu dung han): ", 0, 3650);
        cout << "  Tinh trang khi tra:\n";
        cout << "    0. Khong hu hong\n";
        cout << "    1. Hu hong nhe (Phi: " << item.product.damageFeeMinor << " VND)\n";
        cout << "    2. Hu hong nang (Phi: " << item.product.damageFeeMajor << " VND)\n";
        int dmgChoice = unified_io::readIntRange("  Lua chon (0-2): ", 0, 2);
        item.damageLevel = (dmgChoice == 1) ? MINOR_DAMAGE : ((dmgChoice == 2) ? MAJOR_DAMAGE : NO_DAMAGE);

        if (item.product.isComic) {
            ComicDamageFeeCalculator dmgCalc(
                item.product.rentalPrice, item.product.lateFeePerDay,
                item.product.damageFeeMinor, item.product.damageFeeMajor,
                item.damageLevel, 0.08);
            item.lateFee = dmgCalc.calculateLateFee(item.lateDays, item.product.lateFeePerDay);
            item.damageFee = dmgCalc.calculateDamageFee();
            totalPenaltySubtotal += dmgCalc.calculateSubtotal(0, item.lateFee, item.damageFee);
        } else {
            BoardGameDamageFeeCalculator dmgCalc(
                item.product.rentalPrice, item.product.lateFeePerDay,
                item.product.damageFeeMinor, item.product.damageFeeMajor,
                item.damageLevel, 0.08);
            item.lateFee = dmgCalc.calculateLateFee(item.lateDays, item.product.lateFeePerDay);
            item.damageFee = dmgCalc.calculateDamageFee();
            totalPenaltySubtotal += dmgCalc.calculateSubtotal(0, item.lateFee, item.damageFee);
        }
    }

    cout << "\n==================== BIEN LAI TRA SAN PHAM ===================\n";
    for (size_t i = 0; i < cart.size(); ++i) {
        cout << i + 1 << ". " << cart[i].product.name
             << " | Tre: " << cart[i].lateDays << " ngay (" << cart[i].lateFee << " VND)"
             << " | Hu hong: " << cart[i].damageFee << " VND\n";
    }
    cout << "--------------------------------------------------------------\n";

    if (totalPenaltySubtotal <= 0) {
        cout << "Tat ca san pham duoc tra dung han va nguyen ven! Khong phat sinh phu thu.\n";
    } else {
        double penaltyVAT = feeHelper.calculateVAT(totalPenaltySubtotal);
        double penaltyFinalPayable = feeHelper.calculateFinalPayable(totalPenaltySubtotal);
        cout << "Tong phi tre han + hu hong: " << totalPenaltySubtotal << " VND\n";
        cout << "VAT (8%):                   " << penaltyVAT << " VND\n";
        cout << "TONG PHU THU CAN THANH TOAN: " << penaltyFinalPayable << " VND\n";
        cout << "==============================================================\n";
        Payment* penaltyPayment = executePaymentFlow(penaltyFinalPayable, "THANH TOAN PHU THU TRA HANG");
        if (penaltyPayment) store.payments.push_back(penaltyPayment);
    }
    cout << "\nHoan tat phien thanh toan doc lap.\n";
}

} // namespace payment_ui

// ============================================================================
// PHẦN 8: LUỒNG NGHIỆP VỤ LIÊN KẾT TOÀN CỬA HÀNG (5 PHÂN HỆ KẾT NỐI TRỰC TIẾP)
// ============================================================================
namespace store_flow {

Customer* selectCustomerForOrder(StoreSystem& store) {
    if (store.customers.empty()) {
        cout << "\n[BƯỚC 1 - KHÁCH HÀNG] Danh sách khách hàng đang trống.\n";
        if (unified_io::readYesNo("Bạn có muốn nạp nhanh 6 khách hàng mẫu không? (Y/N): ")) {
            store.loadSampleCustomers();
        } else {
            store.customers.push_back(customer_ui::inputCustomer(store.customers, store.today));
        }
    }

    cout << "\n--- [BƯỚC 1/5] CHỌN KHÁCH HÀNG (Ngày: " << store.today.toString() << ") ---\n";
    for (Customer* c : store.customers) {
        int pct = static_cast<int>(c->getFinalDiscount(store.today) * 100 + 0.5);
        int pts = store.feedbackManager.getCustomerPoints(c->getName());
        cout << "  [" << setw(4) << left << c->getCustomerId() << "] "
             << setw(24) << left << c->getName()
             << " | Mượn: " << c->getCurrentBorrowedCount() << "/" << c->getRentalLimit(store.today)
             << " | Giảm: " << pct << "%"
             << " | Điểm FB: " << pts << "\n";
    }
    cout << "  (Nhập 'NEW' để tạo khách mới, hoặc '0' để hủy đơn)\n";

    for (;;) {
        string id = unified_io::readLineSafe("Nhập mã KH: ");
        if (id == "0") return nullptr;
        if (unified_io::toLowerAscii(id) == "new") {
            Customer* created = customer_ui::inputCustomer(store.customers, store.today);
            store.customers.push_back(created);
            return created;
        }
        Customer* c = store.findCustomerById(id);
        if (c) {
            cout << "  => Đã chọn KH: " << c->getName()
                 << " | Giảm giá hôm nay: " << static_cast<int>(c->getFinalDiscount(store.today) * 100 + 0.5) << "%"
                 << " | Hạn mức còn lại: " << max(0, c->getRentalLimit(store.today) - c->getCurrentBorrowedCount()) << " món\n";
            int pts = store.feedbackManager.getCustomerPoints(c->getName());
            if (pts > 0) {
                cout << "  => Điểm thưởng đánh giá: " << pts << " điểm -> "
                     << store.feedbackManager.getCustomerVoucherTier(c->getName()) << "\n";
            }
            return c;
        }
        cout << "  -> Không tìm thấy mã KH '" << id << "'. Vui lòng nhập lại.\n";
    }
}

Staff* selectStaffForOrder(StoreSystem& store) {
    if (store.staffRoster.size() == 0) {
        cout << "\n[BƯỚC 2 - NHÂN VIÊN] Danh sách nhân viên đang trống.\n";
        if (unified_io::readYesNo("Bạn có muốn nạp nhanh 4 nhân viên mẫu không? (Y/N): ")) {
            store.loadSampleStaff();
        } else {
            staff_ui::inputStaff(store.staffRoster);
        }
    }

    vector<Staff*> allStaff = store.staffRoster.findByRole("");
    if (allStaff.empty()) return nullptr;

    cout << "\n--- [BƯỚC 2/5] CHỌN NHÂN VIÊN XỬ LÝ ĐƠN ---\n";
    for (Staff* s : allStaff) {
        cout << "  [" << s->getId() << "] " << left << setw(24) << s->getName()
             << " | " << s->getRole() << "\n";
    }
    cout << "  (Nhấn Enter để chọn mặc định: " << allStaff[0]->getId() << " - " << allStaff[0]->getName() << ")\n";

    for (;;) {
        string id = unified_io::readLineSafe("Nhập mã nhân viên xử lý (Enter = mặc định): ", true);
        if (id.empty()) return allStaff[0];
        Staff* s = store.staffRoster.findById(id);
        if (s) {
            cout << "  => Nhân viên phụ trách: " << s->getName() << " (" << s->getId() << " - " << s->getRole() << ")\n";
            return s;
        }
        cout << "  -> Không tìm thấy nhân viên mã '" << id << "'.\n";
    }
}

void showQuickCatalog(const StoreSystem& store, int filterMode) {
    // filterMode: 1 = Sách/Truyện (BookProduct), 2 = BoardGame/CardGame (GameProduct), 3 = Phụ kiện (AccessoryProduct)
    cout << "\n" << left << setw(10) << "Ma SP"
         << setw(34) << "Ten san pham"
         << setw(18) << "Phan loai"
         << right << setw(5) << "Ton"
         << setw(12) << "Thue(1)"
         << setw(12) << "Mua(1)" << "\n";
    cout << string(91, '-') << "\n";

    int shown = 0, total = 0;
    for (Product* p : store.products) {
        bool match = false;
        if (filterMode == 1) match = (dynamic_cast<BookProduct*>(p) != nullptr);
        else if (filterMode == 2) match = (dynamic_cast<GameProduct*>(p) != nullptr);
        else if (filterMode == 3) match = (dynamic_cast<AccessoryProduct*>(p) != nullptr);
        if (!match || !p->isAvailable(1)) continue;
        ++total;
        if (shown < 20) {
            string nm = p->getName();
            if (nm.size() > 32) nm = nm.substr(0, 29) + "...";
            cout << fixed << setprecision(0)
                 << left << setw(10) << p->getProductID()
                 << setw(34) << nm
                 << setw(18) << p->getProductType()
                 << right << setw(5) << p->getQuantity()
                 << setw(12) << p->calculateRentalFee(1)
                 << setw(12) << p->calculatePurchaseFee(1) << "\n";
            ++shown;
        }
    }
    if (total == 0) cout << "  (Khong co san pham con hang trong nhom nay)\n";
    else if (total > shown) cout << "  ... (Hien thi " << shown << "/" << total << " SP con hang; co the nhap bat ky Ma SP nao trong kho)\n";
}

void promptPostOrderFeedback(StoreSystem& store, const Customer* customer, const StoreOrder& order) {
    if (!unified_io::readYesNo("\n--- [BƯỚC 5/5] Khách hàng có muốn gửi ĐÁNH GIÁ ngay để tích điểm Voucher? (Y/N): ")) {
        return;
    }

    string targetName = order.items.empty() ? "Cua hang Board & Book" : order.items[0].productName;
    bool firstIsRental = order.items.empty() ? true : order.items[0].isRental;
    bool firstIsGame = order.items.empty() ? false : order.items[0].isGame;

    cout << "  Sản phẩm đánh giá mặc định: " << targetName << "\n";
    string customTarget = unified_io::readLineSafe("  Đổi tên mục đánh giá (Enter để giữ nguyên): ", true);
    if (!customTarget.empty()) targetName = customTarget;

    string fbId = store.generateFeedbackID();
    int rating = unified_io::readIntRange("  Số sao đánh giá tổng quan (1-5): ", 1, 5);
    string comment = unified_io::readLineSafe("  Bình luận của khách (Enter để bỏ qua): ", true);
    FeedbackInfo info{fbId, customer->getName(), targetName, rating, comment};

    try {
        Feedback* fb = nullptr;
        if (firstIsRental && firstIsGame) {
            int days = max(1, order.items[0].duration / 24 + 1);
            bool enough = feedback_ui::readBool("  Thời gian thuê có đủ chơi không?");
            int completeQ = unified_io::readIntRange("  Độ đầy đủ linh kiện (1-5): ", 1, 5);
            int ruleQ = unified_io::readIntRange("  Luật chơi dễ hiểu (1-5): ", 1, 5);
            string missing = unified_io::readLineSafe("  Linh kiện thiếu (Enter nếu đủ): ", true);
            fb = new BoardGameRentalFeedback(info, days, enough, completeQ, ruleQ, missing);
        } else if (firstIsRental && !firstIsGame) {
            int days = max(1, order.items[0].duration * 30);
            bool enough = feedback_ui::readBool("  Thời gian thuê có đủ đọc không?");
            int cond = unified_io::readIntRange("  Tình trạng sách (1-5): ", 1, 5);
            bool dmg = feedback_ui::readBool("  Sách có bị rách/hỏng không?");
            string note = dmg ? unified_io::readLineSafe("  Mô tả hư hỏng: ") : "";
            fb = new ComicRentalFeedback(info, days, enough, cond, dmg, note);
        } else {
            int printQ = unified_io::readIntRange("  Chất lượng sản phẩm / in ấn (1-5): ", 1, 5);
            int packQ = unified_io::readIntRange("  Chất lượng đóng gói (1-5): ", 1, 5);
            int storyQ = unified_io::readIntRange("  Mức độ hài lòng nội dung / trải nghiệm (1-5): ", 1, 5);
            bool collector = feedback_ui::readBool("  Có phải bản sưu tầm / cao cấp không?");
            fb = new ComicPurchaseFeedback(info, printQ, packQ, storyQ, collector);
        }

        if (store.feedbackManager.addFeedback(fb)) {
            int pts = fb->calculateRewardPoints();
            int totalPts = store.feedbackManager.getCustomerPoints(customer->getName());
            cout << "  => Đã ghi nhận đánh giá #" << fbId << " (+" << pts << " điểm thưởng)!\n";
            cout << "  => Tổng điểm của " << customer->getName() << ": " << totalPts << " điểm -> "
                 << store.feedbackManager.getCustomerVoucherTier(customer->getName()) << "\n";
        }
    } catch (const exception& e) {
        cout << "  => Không thể lưu đánh giá: " << e.what() << "\n";
    }
}

// LUỒNG LIÊN KẾT 1: TẠO ĐƠN THUÊ / MUA HÀNG KẾT NỐI ĐỦ 5 PHÂN HỆ
void runLinkedOrderFlow(StoreSystem& store) {
    cout << fixed << setprecision(0);
    cout << "\n==================================================================\n";
    cout << "   LUỒNG GIAO DỊCH LIÊN KẾT 5 PHÂN HỆ (KH -> NV -> KHO -> TT -> FB)\n";
    cout << "==================================================================\n";

    if (store.products.empty()) {
        store.loadCSVProducts();
        store.loadSampleProducts();
        cout << "  -> Đã tự động nạp " << store.inventory.getTotalTrackedProducts() << " sản phẩm vào kho.\n";
    }

    // Bước 1: Chọn Khách hàng
    Customer* customer = selectCustomerForOrder(store);
    if (!customer) return;

    // Bước 2: Chọn Nhân viên xử lý
    Staff* staff = selectStaffForOrder(store);
    if (!staff) return;

    // Bước 3: Chọn sản phẩm từ Kho chung (InventoryManager)
    vector<OrderLineItem> cart;
    int pendingRentQty = 0;

    for (;;) {
        cout << "\n--- [BƯỚC 3/5] CHỌN SẢN PHẨM TỪ KHO CHUNG ---\n";
        cout << "1. Nhóm Sách / Truyện tranh (Thuê theo tháng hoặc Mua)\n";
        cout << "2. Nhóm Board Game / Card Game (Chỉ cho thuê theo giờ)\n";
        cout << "3. Nhóm Phụ kiện CardSleeve / DiceSet (Chỉ bán đứt)\n";
        cout << "4. Tìm nhanh sản phẩm theo từ khóa\n";
        cout << "0. Hoàn tất chọn hàng & Chuyển sang tính tiền\n";
        int cat = unified_io::readIntRange("Chọn (0-4): ", 0, 4);
        if (cat == 0) break;

        if (cat >= 1 && cat <= 3) {
            showQuickCatalog(store, cat);
        } else {
            string kw = unified_io::toLowerAscii(unified_io::readLineSafe("Nhập từ khóa tên/mã SP: "));
            int found = 0;
            for (Product* p : store.products) {
                if (!p->isAvailable(1)) continue;
                if (unified_io::toLowerAscii(p->getProductID()).find(kw) != string::npos ||
                    unified_io::toLowerAscii(p->getName()).find(kw) != string::npos) {
                    cout << "  [" << p->getProductID() << "] " << p->getName()
                         << " (" << p->getProductType() << ") | Tồn: " << p->getQuantity()
                         << " | Thuê(1): " << p->calculateRentalFee(1)
                         << " | Mua(1): " << p->calculatePurchaseFee(1) << "\n";
                    if (++found >= 20) break;
                }
            }
            if (found == 0) { cout << "  -> Không tìm thấy sản phẩm còn hàng phù hợp.\n"; continue; }
        }

        string pid = unified_io::readLineSafe("Nhập mã SP muốn thêm vào giỏ (hoac 0 để quay lại): ");
        if (pid == "0") continue;

        Product* prod = store.inventory.findProduct(pid);
        if (!prod) {
            cout << "  -> Không tìm thấy sản phẩm mã '" << pid << "'.\n";
            continue;
        }
        if (!store.inventory.checkStock(pid, 1)) {
            cout << "  -> Sản phẩm '" << prod->getName() << "' hiện đã hết hàng hoặc bị hỏng!\n";
            continue;
        }

        bool canRentProd = (prod->calculateRentalFee(1) > 0.0);
        bool canBuyProd = (prod->calculatePurchaseFee(1) > 0.0);
        bool isGame = (dynamic_cast<GameProduct*>(prod) != nullptr);

        bool isRental = true;
        if (canRentProd && canBuyProd) {
            cout << "  Hình thức giao dịch cho '" << prod->getName() << "':\n";
            cout << "    1. Thuê (" << prod->calculateRentalFee(1) << " VND/tháng)\n";
            cout << "    2. Mua đứt (" << prod->calculatePurchaseFee(1) << " VND/cái)\n";
            isRental = (unified_io::readIntRange("  Chọn (1-2): ", 1, 2) == 1);
        } else if (canRentProd) {
            isRental = true;
            cout << "  -> Sản phẩm này thuộc nhóm CHO THUÊ (" << (isGame ? "theo giờ" : "theo tháng") << ").\n";
        } else if (canBuyProd) {
            isRental = false;
            cout << "  -> Sản phẩm này thuộc nhóm BÁN ĐỨT.\n";
        } else {
            cout << "  -> Sản phẩm không có giá thuê/mua hợp lệ.\n";
            continue;
        }

        OrderLineItem line;
        line.productID = prod->getProductID();
        line.productName = prod->getName();
        line.productType = prod->getProductType();
        line.isRental = isRental;
        line.isGame = isGame;
        line.lateFeePerDay = prod->getLateFeePerDay();
        auto dmgPair = store.getDamageFeesForProduct(prod);
        line.minorDamageFee = dmgPair.first;
        line.majorDamageFee = dmgPair.second;

        if (isRental) {
            int remainingLimit = customer->getRentalLimit(store.today)
                                 - customer->getCurrentBorrowedCount() - pendingRentQty;
            if (remainingLimit <= 0) {
                cout << "  -> Khách hàng đã chạm hạn mức mượn ("
                     << customer->getRentalLimit(store.today) << " món)! Không thể thuê thêm.\n";
                continue;
            }
            int maxQty = min(prod->getQuantity(), remainingLimit);
            line.quantity = unified_io::readIntRange(
                "  Số lượng thuê (1-" + to_string(maxQty) + "): ", 1, maxQty);

            if (isGame) {
                line.duration = unified_io::readIntRange("  Số giờ thuê (1-720): ", 1, 720);
                // Dùng đa hình Product::calculateRentalFee (giữ nguyên phụ phí hướng dẫn / ưu đãi nhóm)
                // kết hợp BoardGameRentalFeeCalculator cho giá chuẩn
                BoardGameRentalFeeCalculator bgCalc(
                    prod->calculateRentalFee(1), line.lateFeePerDay,
                    line.minorDamageFee, line.majorDamageFee, line.duration, 0.08);
                double polyFee = prod->calculateRentalFee(line.duration);
                line.unitBaseFee = (polyFee > 0.0) ? polyFee : bgCalc.calculateRentalFee();
            } else {
                line.duration = unified_io::readIntRange("  Số tháng thuê (1-120): ", 1, 120);
                ComicRentalFeeCalculator cbCalc(
                    prod->calculateRentalFee(1), line.lateFeePerDay,
                    line.minorDamageFee, line.majorDamageFee, line.duration, 0.08);
                double polyFee = prod->calculateRentalFee(line.duration);
                line.unitBaseFee = (polyFee > 0.0) ? polyFee : cbCalc.calculateRentalFee();
            }
            line.lineTotal = line.unitBaseFee * line.quantity;
            pendingRentQty += line.quantity;
        } else {
            line.quantity = unified_io::readIntRange(
                "  Số lượng mua (1-" + to_string(prod->getQuantity()) + "): ", 1, prod->getQuantity());
            line.duration = 0;
            line.lineTotal = prod->calculatePurchaseFee(line.quantity);
            line.unitBaseFee = line.lineTotal / line.quantity;
        }

        // Trừ tạm hoặc giữ chỗ trong kho ngay khi thêm vào giỏ (sẽ hoàn lại nếu hủy đơn)
        bool stockOk = isRental
            ? store.inventory.reserveStock(pid, line.quantity)
            : store.inventory.decreaseStock(pid, line.quantity);
        if (!stockOk) {
            cout << "  -> Không thể cập nhật kho cho sản phẩm này.\n";
            if (isRental) pendingRentQty -= line.quantity;
            continue;
        }

        cart.push_back(line);
        cout << "  => Đã thêm vào giỏ: " << line.productName
             << " x" << line.quantity
             << (line.isRental ? (" (" + to_string(line.duration) + (line.isGame ? " giờ)" : " tháng)")) : " (Mua)")
             << " = " << unified_io::formatVND(line.lineTotal) << "\n";
    }

    if (cart.empty()) {
        cout << "  -> Giỏ hàng trống. Đã hủy phiên tạo đơn.\n";
        return;
    }

    // Helper hoàn trả tồn kho nếu thanh toán thất bại hoặc khách hủy đơn
    auto rollbackInventory = [&]() {
        for (const auto& item : cart) {
            if (item.isRental) store.inventory.releaseStock(item.productID, item.quantity);
            else store.inventory.increaseStock(item.productID, item.quantity);
        }
    };

    // Bước 4: Tổng hợp hóa đơn (áp dụng % giảm giá từ Phân hệ Khách hàng + VAT 8% từ FeeCalculator)
    StoreOrder order;
    order.orderID = store.generateOrderID();
    order.orderDate = store.today.toString();
    order.customerID = customer->getCustomerId();
    order.customerName = customer->getName();
    order.staffID = staff->getId();
    order.staffName = staff->getName();
    order.staffRole = staff->getRole();
    order.items = cart;
    order.totalRentedCount = pendingRentQty;
    order.hasRentalItems = (pendingRentQty > 0);
    order.returned = !order.hasRentalItems; // Đơn chỉ mua đứt không cần trả hàng

    for (const auto& item : cart) {
        order.subtotalBeforeCustomerDiscount += item.lineTotal;
    }
    order.customerDiscountRate = customer->getFinalDiscount(store.today);
    order.customerDiscountAmount = round(order.subtotalBeforeCustomerDiscount * order.customerDiscountRate);
    order.subtotalAfterDiscount = max(0.0, order.subtotalBeforeCustomerDiscount - order.customerDiscountAmount);

    FeeCalculator feeCalc(0.08);
    order.vatAmount = feeCalc.calculateVAT(order.subtotalAfterDiscount);
    order.finalPayable = feeCalc.calculateFinalPayable(order.subtotalAfterDiscount);

    cout << "\n==================== HÓA ĐƠN LIÊN KẾT [" << order.orderID << "] ====================\n";
    cout << "Ngày lập    : " << order.orderDate << "\n";
    cout << "Khách hàng  : " << order.customerName << " (" << order.customerID << ")\n";
    cout << "Nhân viên   : " << order.staffName << " (" << order.staffID << " - " << order.staffRole << ")\n";
    cout << "------------------------------------------------------------------\n";
    for (size_t i = 0; i < order.items.size(); ++i) {
        const auto& it = order.items[i];
        cout << " " << (i + 1) << ". [" << it.productID << "] " << it.productName
             << " | " << (it.isRental ? "THUÊ" : "MUA")
             << " x" << it.quantity;
        if (it.isRental) cout << " (" << it.duration << (it.isGame ? " giờ" : " tháng") << ")";
        cout << " -> " << unified_io::formatVND(it.lineTotal) << "\n";
    }
    cout << "------------------------------------------------------------------\n";
    cout << "Tạm tính gốc                       : " << unified_io::formatVND(order.subtotalBeforeCustomerDiscount) << "\n";
    cout << "Giảm giá KH (" << static_cast<int>(order.customerDiscountRate * 100 + 0.5)
         << "% theo hạng/sinh nhật) : -" << unified_io::formatVND(order.customerDiscountAmount) << "\n";
    cout << "Tạm tính sau giảm                  : " << unified_io::formatVND(order.subtotalAfterDiscount) << "\n";
    cout << "Thuế VAT (8%)                      : " << unified_io::formatVND(order.vatAmount) << "\n";
    cout << "TỔNG TIỀN PHẢI THANH TOÁN          : " << unified_io::formatVND(order.finalPayable) << "\n";
    cout << "==================================================================\n";

    // Thanh toán bằng Phân hệ 5 (tự điền mã NV & tên thu ngân từ Phân hệ 2)
    string pmId = store.generatePaymentID();
    string methodName;
    Payment* payment = payment_ui::executePaymentFlow(
        order.finalPayable,
        "BƯỚC 4/5 - THANH TOÁN HÓA ĐƠN " + order.orderID,
        pmId,
        "TX-" + order.orderID,
        order.orderDate,
        staff->getId(),
        staff->getName(),
        &methodName
    );

    if (!payment || payment->getStatus() != PAID) {
        cout << "\n=> Thanh toán chưa thành công! Hệ thống đã tự động hoàn trả tồn kho.\n";
        rollbackInventory();
        delete payment;
        return;
    }

    // Cập nhật số món đang mượn vào Phân hệ Khách hàng
    if (order.totalRentedCount > 0) {
        customer->borrowItems(order.totalRentedCount, store.today);
    }

    order.paymentID = payment->getPaymentID();
    order.paymentMethod = methodName;
    order.paymentStatus = payment->getStatus();

    // Tùy chọn hủy đơn & hoàn tiền ngay
    if (unified_io::readYesNo("\nKhách có muốn hủy đơn và hoàn tiền ngay không? (Y/N): ")) {
        double deduction = unified_io::readDoubleMin("Nhập phí khấu trừ (0 nếu hoàn 100%): ", 0);
        double refundVal = feeCalc.calculateRefundAmount(payment->getTotalAmount(), deduction);
        PaymentResult rf = payment->refundPayment();
        cout << "  => " << rf.message << " Số tiền hoàn lại: " << unified_io::formatVND(refundVal) << "\n";
        rollbackInventory();
        if (order.totalRentedCount > 0) {
            customer->returnItems(order.totalRentedCount);
        }
        order.paymentStatus = payment->getStatus();
        order.returned = true;
        store.payments.push_back(payment);
        store.orders.push_back(order);
        cout << "  => Đã hoàn trả tồn kho & cập nhật lại hạn mức mượn cho khách hàng!\n";
        return;
    }

    store.payments.push_back(payment);
    store.orders.push_back(order);
    cout << "\n=> ĐƠN HÀNG " << order.orderID << " ĐÃ HOÀN TẤT & ĐỒNG BỘ KHO + KHÁCH HÀNG!\n";

    // Bước 5: Mời khách gửi đánh giá tích điểm vào FeedbackManager
    promptPostOrderFeedback(store, customer, order);
}

// LUỒNG LIÊN KẾT 2: TRẢ SẢN PHẨM & TÍNH PHỤ THU THEO ĐƠN ĐÃ THUÊ
void runLinkedReturnFlow(StoreSystem& store) {
    cout << fixed << setprecision(0);
    vector<size_t> openIndices;
    for (size_t i = 0; i < store.orders.size(); ++i) {
        if (store.orders[i].hasRentalItems && !store.orders[i].returned &&
            store.orders[i].paymentStatus == PAID) {
            openIndices.push_back(i);
        }
    }

    if (openIndices.empty()) {
        cout << "\n=> Hiện không có đơn thuê nào đang mở cần trả.\n";
        return;
    }

    cout << "\n============ DANH SÁCH ĐƠN THUÊ ĐANG MỞ (" << openIndices.size() << " đơn) ============\n";
    for (size_t idx : openIndices) {
        const auto& o = store.orders[idx];
        cout << "  [" << o.orderID << "] KH: " << o.customerName << " (" << o.customerID << ")"
             << " | Ngày thuê: " << o.orderDate
             << " | Đang thuê: " << o.totalRentedCount << " món\n";
    }

    string oid = unified_io::readLineSafe("Nhập mã đơn cần trả (hoặc 0 để hủy): ");
    if (oid == "0") return;

    StoreOrder* targetOrder = nullptr;
    for (size_t idx : openIndices) {
        if (store.orders[idx].orderID == oid) {
            targetOrder = &store.orders[idx];
            break;
        }
    }
    if (!targetOrder) {
        cout << "  -> Không tìm thấy đơn thuê đang mở có mã '" << oid << "'.\n";
        return;
    }

    cout << "\n--- KIỂM TRA TÌNH TRẠNG SẢN PHẨM KHI TRẢ [" << targetOrder->orderID << "] ---\n";
    FeeCalculator feeHelper(0.08);
    double totalPenaltySubtotal = 0.0;

    for (auto& item : targetOrder->items) {
        if (!item.isRental) continue;
        cout << "\nSản phẩm: [" << item.productID << "] " << item.productName
             << " (SL: " << item.quantity << ")\n";
        item.lateDays = unified_io::readIntRange("  Số ngày trễ hạn (0 nếu đúng hạn): ", 0, 3650);
        cout << "  Tình trạng khi trả:\n";
        cout << "    0. Nguyên vẹn (0 VND)\n";
        cout << "    1. Hư hỏng nhẹ (" << unified_io::formatVND(item.minorDamageFee) << "/món)\n";
        cout << "    2. Hư hỏng nặng (" << unified_io::formatVND(item.majorDamageFee) << "/món)\n";
        int dmgChoice = unified_io::readIntRange("  Chọn tình trạng (0-2): ", 0, 2);
        item.damageLevel = (dmgChoice == 1) ? MINOR_DAMAGE
                           : ((dmgChoice == 2) ? MAJOR_DAMAGE : NO_DAMAGE);

        double oneLate = 0.0, oneDmg = 0.0;
        if (item.isGame) {
            BoardGameDamageFeeCalculator dmgCalc(
                item.unitBaseFee, item.lateFeePerDay,
                item.minorDamageFee, item.majorDamageFee,
                item.damageLevel, 0.08);
            oneLate = dmgCalc.calculateLateFee(item.lateDays, item.lateFeePerDay);
            oneDmg = dmgCalc.calculateDamageFee();
        } else {
            ComicDamageFeeCalculator dmgCalc(
                item.unitBaseFee, item.lateFeePerDay,
                item.minorDamageFee, item.majorDamageFee,
                item.damageLevel, 0.08);
            oneLate = dmgCalc.calculateLateFee(item.lateDays, item.lateFeePerDay);
            oneDmg = dmgCalc.calculateDamageFee();
        }
        item.lateFeePaid = oneLate * item.quantity;
        item.damageFeePaid = oneDmg * item.quantity;
        totalPenaltySubtotal += feeHelper.calculateSubtotal(0.0, item.lateFeePaid, item.damageFeePaid);
    }

    cout << "\n==================== BIÊN LAI TRẢ HÀNG [" << targetOrder->orderID << "] ====================\n";
    for (const auto& item : targetOrder->items) {
        if (!item.isRental) continue;
        cout << " - " << item.productName << " x" << item.quantity
             << " | Trễ: " << item.lateDays << " ngày (" << unified_io::formatVND(item.lateFeePaid) << ")"
             << " | Hư hỏng: " << unified_io::formatVND(item.damageFeePaid) << "\n";
    }

    if (totalPenaltySubtotal > 0.0) {
        double penVAT = feeHelper.calculateVAT(totalPenaltySubtotal);
        double penFinal = feeHelper.calculateFinalPayable(totalPenaltySubtotal);
        cout << "------------------------------------------------------------------\n";
        cout << "Tổng phí trễ hạn + hư hỏng : " << unified_io::formatVND(totalPenaltySubtotal) << "\n";
        cout << "VAT (8%)                   : " << unified_io::formatVND(penVAT) << "\n";
        cout << "TỔNG PHỤ THU CẦN THANH TOÁN: " << unified_io::formatVND(penFinal) << "\n";
        cout << "==================================================================\n";

        string pmId = store.generatePaymentID();
        Payment* penPay = payment_ui::executePaymentFlow(
            penFinal,
            "THANH TOÁN PHỤ THU TRẢ HÀNG " + targetOrder->orderID,
            pmId,
            "TX-RET-" + targetOrder->orderID,
            store.today.toString(),
            targetOrder->staffID,
            targetOrder->staffName
        );
        if (!penPay || penPay->getStatus() != PAID) {
            cout << "=> Thanh toán phụ thu chưa hoàn tất! Đơn thuê vẫn giữ trạng thái đang mở.\n";
            delete penPay;
            return;
        }
        targetOrder->penaltyPaid = penPay->getTotalAmount();
        targetOrder->penaltyPaymentID = penPay->getPaymentID();
        store.payments.push_back(penPay);
    } else {
        cout << "=> Tất cả sản phẩm đều đúng hạn và nguyên vẹn! Không phát sinh phụ thu.\n";
    }

    // Đồng bộ giải phóng tồn kho & cập nhật trả đồ cho khách hàng
    for (const auto& item : targetOrder->items) {
        if (item.isRental) {
            store.inventory.releaseStock(item.productID, item.quantity);
        }
    }
    if (Customer* cust = store.findCustomerById(targetOrder->customerID)) {
        cust->returnItems(targetOrder->totalRentedCount);
    }
    targetOrder->returned = true;
    cout << "=> Đã giải phóng tồn kho (releaseStock) và cập nhật trả "
         << targetOrder->totalRentedCount << " món cho khách hàng " << targetOrder->customerName << "!\n";

    if (Customer* cust = store.findCustomerById(targetOrder->customerID)) {
        promptPostOrderFeedback(store, cust, *targetOrder);
    }
}

// DASHBOARD TỔNG QUAN CỬA HÀNG & LỊCH SỬ GIAO DỊCH
void showDashboard(const StoreSystem& store) {
    cout << fixed << setprecision(2);
    double totalRevenue = 0.0;
    double totalRefunded = 0.0;
    int paidCount = 0, refundedCount = 0;
    for (const Payment* p : store.payments) {
        if (p->getStatus() == PAID) {
            totalRevenue += p->getTotalAmount();
            ++paidCount;
        } else if (p->getStatus() == REFUNDED) {
            totalRefunded += p->getTotalAmount();
            ++refundedCount;
        }
    }

    int openRentals = 0;
    for (const auto& o : store.orders) {
        if (o.hasRentalItems && !o.returned && o.paymentStatus == PAID) ++openRentals;
    }

    cout << "\n==================================================================\n";
    cout << "          DASHBOARD TỔNG QUAN CỬA HÀNG BOARD & BOOK\n";
    cout << "==================================================================\n";
    cout << " Ngày hệ thống              : " << store.today.toString() << "\n";
    cout << " [1] Kho sản phẩm           : " << store.inventory.getTotalTrackedProducts() << " mặt hàng"
         << " (CSV: " << (store.csvLoaded ? "Đã nạp" : "Chưa nạp") << ")\n";
    cout << " [2] Đội ngũ nhân viên      : " << store.staffRoster.size() << " người\n";
    cout << " [3] Khách hàng             : " << Customer::getTotalCustomers() << " khách hàng\n";
    cout << " [4] Đánh giá & Phản hồi    : " << store.feedbackManager.getTotalCount() << " bài"
         << " | Điểm TB: " << store.feedbackManager.calculateAverageScore() << "/5.00\n";
    cout << " [5] Giao dịch & Doanh thu  : " << store.orders.size() << " đơn liên kết ("
         << openRentals << " đơn thuê đang mở)\n";
    cout << "     Phiếu thu thành công   : " << paidCount << " phiếu | Tổng thu: "
         << unified_io::formatVND(totalRevenue) << "\n";
    if (refundedCount > 0) {
        cout << "     Phiếu đã hoàn tiền     : " << refundedCount << " phiếu | Giá trị gốc: "
             << unified_io::formatVND(totalRefunded) << "\n";
    }
    cout << "==================================================================\n";

    if (!store.orders.empty()) {
        cout << "\n--- LỊCH SỬ ĐƠN HÀNG LIÊN KẾT ---\n";
        for (const auto& o : store.orders) {
            cout << " [" << o.orderID << "] " << o.orderDate
                 << " | KH: " << o.customerName << " (" << o.customerID << ")"
                 << " | NV: " << o.staffName << " (" << o.staffID << ")\n"
                 << "     Tổng TT: " << unified_io::formatVND(o.finalPayable)
                 << " (" << o.paymentMethod << " - " << o.paymentID << ")";
            if (o.paymentStatus == REFUNDED) cout << " [ĐÃ HOÀN TIỀN]";
            else if (o.hasRentalItems) cout << (o.returned ? " [ĐÃ TRẢ ĐỒ]" : " [ĐANG THUÊ]");
            else cout << " [ĐƠN MUA]";
            if (o.penaltyPaid > 0.0) {
                cout << " | Phụ thu trả: " << unified_io::formatVND(o.penaltyPaid);
            }
            cout << "\n";
        }
    }
}

void loadAllSampleData(StoreSystem& store) {
    int nCsv = store.loadCSVProducts();
    int nProd = store.loadSampleProducts();
    int nStaff = store.loadSampleStaff();
    int nCust = store.loadSampleCustomers();
    int nFb = store.loadSampleFeedbacks();
    cout << "\n================ ĐÃ NẠP DỮ LIỆU MẪU TOÀN HỆ THỐNG ================\n";
    cout << "  + Sản phẩm từ CSV     : +" << nCsv << " SP\n";
    cout << "  + Sản phẩm mẫu 10 lớp : +" << nProd << " SP (Tổng kho: "
         << store.inventory.getTotalTrackedProducts() << ")\n";
    cout << "  + Nhân viên mẫu       : +" << nStaff << " NV (Tổng: " << store.staffRoster.size() << ")\n";
    cout << "  + Khách hàng mẫu      : +" << nCust << " KH (Tổng: " << Customer::getTotalCustomers() << ")\n";
    cout << "  + Đánh giá mẫu 8 loại : +" << nFb << " FB (Tổng: " << store.feedbackManager.getTotalCount() << ")\n";
    cout << "==================================================================\n";
}

} // namespace store_flow

// ============================================================================
// PHẦN 9: HÀM MAIN CHÍNH — MENU TỔNG ĐIỀU HƯỚNG TOÀN HỆ THỐNG
// ============================================================================
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    StoreSystem store;

    // Tự động nạp CSV nếu tìm thấy trong thư mục hiện tại + 10 SP mẫu đủ 3 nhánh
    int autoCsv = store.loadCSVProducts();
    int autoSampleProd = store.loadSampleProducts();

    cout << "==================================================================\n";
    cout << "    HỆ THỐNG QUẢN LÝ CỬA HÀNG TRUYỆN TRANH & BOARDGAME (OOP C++)\n";
    cout << "                 PHIÊN BẢN TÍCH HỢP 5 PHÂN HỆ\n";
    cout << "==================================================================\n";
    cout << "  Khởi tạo kho: " << store.inventory.getTotalTrackedProducts() << " sản phẩm"
         << " (CSV: " << autoCsv << ", Mẫu 10 lớp: " << autoSampleProd << ") | Ngày: "
         << store.today.toString() << "\n";

    try {
        for (;;) {
            cout << "\n========================= MENU TỔNG HỢP ==========================\n";
            cout << "  [NGHIỆP VỤ LIÊN KẾT TOÀN CỬA HÀNG]\n";
            cout << "  1. Tạo đơn Thuê / Mua liên kết (KH -> NV -> Kho -> Thanh toán -> Đánh giá)\n";
            cout << "  2. Trả sản phẩm & Tính phụ thu trễ hạn / hư hỏng theo đơn thuê\n";
            cout << "  3. Dashboard tổng quan cửa hàng & Lịch sử đơn hàng / doanh thu\n";
            cout << "  ----------------------------------------------------------------\n";
            cout << "  [5 PHÂN HỆ QUẢN LÝ CHI TIẾT TRÊN DỮ LIỆU DÙNG CHUNG]\n";
            cout << "  4. Phân hệ 1: Quản lý Sản phẩm & Tồn kho (Product & InventoryManager)\n";
            cout << "  5. Phân hệ 2: Quản lý Nhân viên (Staff & StaffRoster)\n";
            cout << "  6. Phân hệ 3: Quản lý Khách hàng (Customer & IRenewable)\n";
            cout << "  7. Phân hệ 4: Quản lý Đánh giá & Phản hồi (Feedback & RewardSystem)\n";
            cout << "  8. Phân hệ 5: Tính phí & Thanh toán độc lập từ CSV (Fee & Payment)\n";
            cout << "  ----------------------------------------------------------------\n";
            cout << "  9. Nạp nhanh toàn bộ dữ liệu mẫu cho cả 5 phân hệ (Demo nhanh)\n";
            cout << "  0. Thoát chương trình\n";
            cout << "==================================================================\n";

            int choice = unified_io::readIntRange("Nhập lựa chọn của bạn (0-9): ", 0, 9);
            switch (choice) {
            case 0:
                cout << "Cảm ơn bạn đã sử dụng Hệ thống Board & Book! Tạm biệt!\n";
                return 0;
            case 1: store_flow::runLinkedOrderFlow(store); break;
            case 2: store_flow::runLinkedReturnFlow(store); break;
            case 3: store_flow::showDashboard(store); break;
            case 4: product_ui::runMenu(store); break;
            case 5: staff_ui::runMenu(store); break;
            case 6: customer_ui::runMenu(store); break;
            case 7: feedback_ui::runMenu(store); break;
            case 8: payment_ui::runStandaloneCSVFlow(store); break;
            case 9: store_flow::loadAllSampleData(store); break;
            }
        }
    } catch (const InputClosed& e) {
        cout << "\n" << e.what() << "\n";
        return 0;
    } catch (const exception& e) {
        cerr << "\n[LỖI HỆ THỐNG] " << e.what() << "\n";
        return 1;
    }
}

