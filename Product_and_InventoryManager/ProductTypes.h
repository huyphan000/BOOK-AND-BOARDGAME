#ifndef PRODUCT_TYPES_H
#define PRODUCT_TYPES_H

#include <string>
#include "Product.h"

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

#endif
