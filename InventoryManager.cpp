#include "InventoryManager.h"
#include <algorithm>

using namespace std;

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
