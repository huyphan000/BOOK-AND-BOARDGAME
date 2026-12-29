#include "ProductTypes.h"
#include <iostream>

using namespace std;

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
