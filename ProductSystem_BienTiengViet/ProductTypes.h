#ifndef PRODUCT_TYPES_H
#define PRODUCT_TYPES_H

#include <string>
#include "Product.h"

// =====================================================================
// NHANH 1: SACH (BookProduct -> ComicBook/MangaSet/LightNovel -> Tang 4)
// =====================================================================

// 4. BookProduct (Abstract - Tang 2)
class BookProduct : public Product {
protected:
    std::string tacGia;
    std::string nhaXuatBan;
    std::string theLoai;

public:
    BookProduct(std::string ma, std::string ten, double gia, int soLuong, ProductStatus tt,
                std::string tg, std::string nxb, std::string tl,
                double phiTreHan = 0.0, double phiDenBu = -1.0);

    std::string getAuthor() const;
    std::string getPublisher() const;
    std::string getGenre() const;

    bool setAuthor(const std::string& tg);
    bool setPublisher(const std::string& nxb);
    bool setGenre(const std::string& tl);

    bool validateBookInfo() const;
    void display() const override;
};

// 5. ComicBook (Tang 3 - Cha Tang 4)
class ComicBook : public BookProduct {
protected:
    int soTap;
    double giaThue;
    double giaMua;

public:
    ComicBook(std::string ma, std::string ten, int soLuong, ProductStatus tt,
              std::string tg, std::string nxb, std::string tl,
              int tap, double gThue, double gMua,
              double phiTreHan = 0.0, double phiDenBu = -1.0);

    int getVolume() const;
    double getRentalPrice() const;
    double getPurchasePrice() const;

    bool setVolume(int tap);
    bool setRentalPrice(double gThue);
    bool setPurchasePrice(double gMua);

    std::string getProductType() const override;
    double calculateRentalFee(int soThang) const override;
    double calculatePurchaseFee(int soLuong) const override;
    void display() const override;
};

// 6. MangaSet (Tang 3 - Da ke thua IDiscountable)
class MangaSet : public BookProduct, public IDiscountable {
private:
    int tongSoTap;
    double tiLeGiamTronBo;
    double giaThueTronBo;

public:
    MangaSet(std::string ma, std::string ten, double giaBo, int soLuong, ProductStatus tt,
             std::string tg, std::string nxb, std::string tl,
             int soTapBo, double tiLeGiam, double gThueBo,
             double phiTreHan = 0.0, double phiDenBu = -1.0);

    int getTotalVolumes() const;
    double getBundleDiscount() const;
    double getRentalPrice() const;

    double getDiscountRate() const override;
    double calculateDiscount(double soTien) const override;
    double getFinalPrice(double soTien) const override;
    double calculateBundleDiscount() const;
    double calculateBundlePrice() const;

    std::string getProductType() const override;
    double calculateRentalFee(int soThang) const override;
    double calculatePurchaseFee(int soLuong) const override;
    void display() const override;
};

// 7. LightNovel (Tang 3)
class LightNovel : public BookProduct {
private:
    int soTrang;
    std::string dichGia;
    double giaThue;
    double giaMua;

public:
    LightNovel(std::string ma, std::string ten, int soLuong, ProductStatus tt,
               std::string tg, std::string nxb, std::string tl,
               int trang, std::string ngDich, double gThue, double gMua,
               double phiTreHan = 0.0, double phiDenBu = -1.0);

    int getPageCount() const;
    std::string getTranslator() const;
    double getRentalPrice() const;
    double getPurchasePrice() const;

    bool setPageCount(int trang);
    bool setTranslator(const std::string& ngDich);
    bool setRentalPrice(double gThue);
    bool setPurchasePrice(double gMua);

    std::string getProductType() const override;
    double calculateRentalFee(int soThang) const override;
    double calculatePurchaseFee(int soLuong) const override;
    void display() const override;
};

// 8. StandardComic (Tang 4)
class StandardComic : public ComicBook {
private:
    bool laBanTaiBan;

public:
    StandardComic(std::string ma, std::string ten, int soLuong, ProductStatus tt,
                  std::string tg, std::string nxb, std::string tl,
                  int tap, double gThue, double gMua, bool taiBan = false,
                  double phiTreHan = 0.0, double phiDenBu = -1.0);

    bool getIsReprint() const;
    bool setIsReprint(bool taiBan);

    std::string getProductType() const override;
    void display() const override;
};

// 9. CollectorComic (Tang 4 - Da ke thua IDiscountable)
class CollectorComic : public ComicBook, public IDiscountable {
private:
    std::string maAnBan;
    double tienCocThue;
    double tiLeGiamHoiVien;

public:
    CollectorComic(std::string ma, std::string ten, int soLuong, ProductStatus tt,
                   std::string tg, std::string nxb, std::string tl,
                   int tap, double gThue, double gMua,
                   std::string anBan, double tienCoc, double giamHoiVien = 0.10,
                   double phiTreHan = 0.0, double phiDenBu = -1.0);

    std::string getEditionCode() const;
    double getDepositFee() const;

    double getDiscountRate() const override;
    double calculateDiscount(double soTien) const override;
    double getFinalPrice(double soTien) const override;

    std::string getProductType() const override;
    double calculateRentalFee(int soThang) const override;
    double calculatePurchaseFee(int soLuong) const override;
    void display() const override;
};

// =====================================================================
// NHANH 2: TRO CHOI (GameProduct -> BoardGame/CardGame -> Tang 4)
// =====================================================================

// 10. GameProduct (Abstract - Tang 2)
class GameProduct : public Product {
protected:
    std::string nhaPhatHanh;
    int soNguoiToiThieu;
    int soNguoiToiDa;
    int thoiGianChoi;
    int doTuoiToiThieu;

public:
    GameProduct(std::string ma, std::string ten, double gia, int soLuong, ProductStatus tt,
                std::string nph, int nguoiMin, int nguoiMax, int phutChoi, int tuoiMin,
                double phiTreHan = 0.0, double phiDenBu = -1.0);

    std::string getPublisher() const;
    int getMinPlayers() const;
    int getMaxPlayers() const;
    int getPlayTime() const;
    int getMinAge() const;

    bool setPlayerRange(int nguoiMin, int nguoiMax);
    bool setPlayTime(int phutChoi);
    bool setMinAge(int tuoiMin);

    virtual bool checkPlayerLimit(int soNguoi) const;
    bool isAgeSuitable(int doTuoi) const;
    void display() const override;
};

// 11. BoardGame (Tang 3 - Cha Tang 4)
class BoardGame : public GameProduct {
protected:
    double giaThueTheoGio;

public:
    BoardGame(std::string ma, std::string ten, int soLuong, ProductStatus tt,
              std::string nph, int nguoiMin, int nguoiMax, int phutChoi, int tuoiMin,
              double giaGio, double phiTreHan = 0.0, double phiDenBu = -1.0);

    double getHourlyRate() const;
    bool setHourlyRate(double giaGio);

    std::string getProductType() const override;
    double calculateRentalFee(int soGio) const override;
    double calculatePurchaseFee(int soLuong) const override;
    void display() const override;
};

// 12. CardGame (Tang 3 - Da ke thua IDiscountable)
class CardGame : public GameProduct, public IDiscountable {
private:
    int soLaBai;
    std::string nhomTheBai;
    double giaThueTheoGio;

public:
    CardGame(std::string ma, std::string ten, int soLuong, ProductStatus tt,
             std::string nph, int nguoiMin, int nguoiMax, int phutChoi, int tuoiMin,
             int tongLaBai, std::string nhomThe, double giaGio,
             double phiTreHan = 0.0, double phiDenBu = -1.0);

    int getCardCount() const;
    std::string getCategory() const;
    double getHourlyRate() const;
    bool setHourlyRate(double giaGio);

    double getDiscountRate() const override;
    double calculateDiscount(double soTien) const override;
    double getFinalPrice(double soTien) const override;

    std::string getProductType() const override;
    double calculateRentalFee(int soGio) const override;
    double calculatePurchaseFee(int soLuong) const override;
    void display() const override;
};

// 13. StrategyBoardGame (Tang 4)
class StrategyBoardGame : public BoardGame {
private:
    int doKho;
    double phiHuongDan;

public:
    StrategyBoardGame(std::string ma, std::string ten, int soLuong, ProductStatus tt,
                      std::string nph, int nguoiMin, int nguoiMax, int phutChoi, int tuoiMin,
                      double giaGio, int mucDoKho, double phiHD,
                      double phiTreHan = 0.0, double phiDenBu = -1.0);

    int getComplexityLevel() const;
    double getGuideFee() const;

    std::string getProductType() const override;
    double calculateRentalFee(int soGio) const override;
    void display() const override;
};

// 14. PartyBoardGame (Tang 4 - Da ke thua IDiscountable)
class PartyBoardGame : public BoardGame, public IDiscountable {
private:
    bool choiTheoDoi;
    double tiLeGiamNhom;

public:
    PartyBoardGame(std::string ma, std::string ten, int soLuong, ProductStatus tt,
                   std::string nph, int nguoiMin, int nguoiMax, int phutChoi, int tuoiMin,
                   double giaGio, bool theoDoi, double giamNhom = 0.15,
                   double phiTreHan = 0.0, double phiDenBu = -1.0);

    bool isTeamBased() const;

    double getDiscountRate() const override;
    double calculateDiscount(double soTien) const override;
    double getFinalPrice(double soTien) const override;

    std::string getProductType() const override;
    double calculateRentalFee(int soGio) const override;
    void display() const override;
};

// =====================================================================
// NHANH 3: PHU KIEN (AccessoryProduct -> CardSleeve / DiceSet)
// =====================================================================

// 15. AccessoryProduct (Abstract - Tang 2)
class AccessoryProduct : public Product {
protected:
    std::string thuongHieu;
    std::string chatLieu;
    int soThangBaoHanh;

public:
    AccessoryProduct(std::string ma, std::string ten, double gia, int soLuong, ProductStatus tt,
                     std::string hang, std::string vl, int thangBH,
                     double phiTreHan = 0.0, double phiDenBu = -1.0);

    std::string getBrand() const;
    std::string getMaterial() const;
    int getWarrantyMonths() const;

    bool setBrand(const std::string& hang);
    bool setMaterial(const std::string& vl);
    bool setWarrantyMonths(int thangBH);

    bool hasWarranty() const;
    double calculateRentalFee(int thoiLuong) const override;
    void display() const override;
};

// 16. CardSleeve (Tang 3 - Chi ban)
class CardSleeve : public AccessoryProduct {
private:
    std::string kichThuocBoc;
    int soLaMoiGoi;

public:
    CardSleeve(std::string ma, std::string ten, double gia, int soLuong, ProductStatus tt,
               std::string hang, std::string vl, int thangBH,
               std::string kichThuoc, int soLaGoi,
               double phiTreHan = 0.0, double phiDenBu = -1.0);

    std::string getSleeveSize() const;
    int getPackCount() const;
    bool setSleeveSize(const std::string& kichThuoc);
    bool setPackCount(int soLaGoi);

    std::string getProductType() const override;
    double calculatePurchaseFee(int soGoi) const override;
    void display() const override;
};

// 17. DiceSet (Tang 3 - Chi ban)
class DiceSet : public AccessoryProduct {
private:
    int soVienXucXac;
    std::string loaiXucXac;

public:
    DiceSet(std::string ma, std::string ten, double gia, int soLuong, ProductStatus tt,
            std::string hang, std::string vl, int thangBH,
            int soVien, std::string loaiVien,
            double phiTreHan = 0.0, double phiDenBu = -1.0);

    int getDiceCount() const;
    std::string getDiceType() const;
    bool setDiceCount(int soVien);
    bool setDiceType(const std::string& loaiVien);

    std::string getProductType() const override;
    double calculatePurchaseFee(int soBo) const override;
    void display() const override;
};

#endif
