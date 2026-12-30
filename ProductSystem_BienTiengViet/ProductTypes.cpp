#include "ProductTypes.h"
#include <iostream>

using namespace std;

// =====================================================================
// 4. BookProduct
// =====================================================================
BookProduct::BookProduct(string ma, string ten, double gia, int soLuong, ProductStatus tt,
                         string tg, string nxb, string tl,
                         double phiTreHan, double phiDenBu)
    : Product(ma, ten, gia, soLuong, tt, phiTreHan, phiDenBu) {
    tacGia = tg.empty() ? "Chua ro" : tg;
    nhaXuatBan = nxb.empty() ? "Chua ro" : nxb;
    theLoai = tl.empty() ? "Chua phan loai" : tl;
}

string BookProduct::getAuthor() const { return tacGia; }
string BookProduct::getPublisher() const { return nhaXuatBan; }
string BookProduct::getGenre() const { return theLoai; }

bool BookProduct::setAuthor(const string& tg) {
    if (tg.empty()) return false;
    tacGia = tg;
    return true;
}

bool BookProduct::setPublisher(const string& nxb) {
    if (nxb.empty()) return false;
    nhaXuatBan = nxb;
    return true;
}

bool BookProduct::setGenre(const string& tl) {
    if (tl.empty()) return false;
    theLoai = tl;
    return true;
}

bool BookProduct::validateBookInfo() const {
    return !tenSanPham.empty() && !tacGia.empty() && !nhaXuatBan.empty();
}

void BookProduct::display() const {
    Product::display();
    cout << " Tac gia: " << tacGia << " | NXB: " << nhaXuatBan << endl;
    cout << " The loai: " << theLoai << endl;
}

// =====================================================================
// 5. ComicBook
// =====================================================================
ComicBook::ComicBook(string ma, string ten, int soLuong, ProductStatus tt,
                     string tg, string nxb, string tl,
                     int tap, double gThue, double gMua,
                     double phiTreHan, double phiDenBu)
    : BookProduct(ma, ten, gMua, soLuong, tt, tg, nxb, tl, phiTreHan, phiDenBu) {
    soTap = (tap > 0) ? tap : 1;
    giaThue = (gThue >= 0.0) ? gThue : 0.0;
    giaMua = (gMua >= 0.0) ? gMua : 0.0;
}

int ComicBook::getVolume() const { return soTap; }
double ComicBook::getRentalPrice() const { return giaThue; }
double ComicBook::getPurchasePrice() const { return giaMua; }

bool ComicBook::setVolume(int tap) {
    if (tap <= 0) return false;
    soTap = tap;
    return true;
}

bool ComicBook::setRentalPrice(double gThue) {
    if (gThue < 0.0) return false;
    giaThue = gThue;
    return true;
}

bool ComicBook::setPurchasePrice(double gMua) {
    if (gMua < 0.0) return false;
    giaMua = gMua;
    giaCoSo = gMua;
    return true;
}

string ComicBook::getProductType() const {
    return "ComicBook";
}

double ComicBook::calculateRentalFee(int soThang) const {
    if (soThang <= 0) return 0.0;
    return giaThue * soThang;
}

double ComicBook::calculatePurchaseFee(int soLuong) const {
    if (soLuong <= 0) return 0.0;
    return giaMua * soLuong;
}

void ComicBook::display() const {
    BookProduct::display();
    cout << " So tap: Tap " << soTap << endl;
    cout << " Gia thue/thang: " << giaThue
         << " VND | Gia mua/cuon: " << giaMua << " VND" << endl;
}

// =====================================================================
// 6. MangaSet
// =====================================================================
MangaSet::MangaSet(string ma, string ten, double giaBo, int soLuong, ProductStatus tt,
                   string tg, string nxb, string tl,
                   int soTapBo, double tiLeGiam, double gThueBo,
                   double phiTreHan, double phiDenBu)
    : BookProduct(ma, ten, giaBo, soLuong, tt, tg, nxb, tl, phiTreHan, phiDenBu) {
    tongSoTap = (soTapBo >= 2) ? soTapBo : 2;
    tiLeGiamTronBo = (tiLeGiam >= 0.0 && tiLeGiam <= 0.5) ? tiLeGiam : 0.15;
    giaThueTronBo = (gThueBo >= 0.0) ? gThueBo : 0.0;
}

int MangaSet::getTotalVolumes() const { return tongSoTap; }
double MangaSet::getBundleDiscount() const { return tiLeGiamTronBo; }
double MangaSet::getRentalPrice() const { return giaThueTronBo; }

double MangaSet::getDiscountRate() const {
    return tiLeGiamTronBo;
}

double MangaSet::calculateDiscount(double soTien) const {
    if (soTien <= 0.0) return 0.0;
    return soTien * tiLeGiamTronBo;
}

double MangaSet::getFinalPrice(double soTien) const {
    if (soTien <= 0.0) return 0.0;
    return soTien - calculateDiscount(soTien);
}

double MangaSet::calculateBundleDiscount() const {
    return calculateDiscount(giaCoSo);
}

double MangaSet::calculateBundlePrice() const {
    return getFinalPrice(giaCoSo);
}

string MangaSet::getProductType() const {
    return "MangaSet";
}

double MangaSet::calculateRentalFee(int soThang) const {
    if (soThang <= 0) return 0.0;
    return getFinalPrice(giaThueTronBo * soThang);
}

double MangaSet::calculatePurchaseFee(int soLuong) const {
    if (soLuong <= 0) return 0.0;
    return getFinalPrice(giaCoSo * soLuong);
}

void MangaSet::display() const {
    BookProduct::display();
    cout << " Tong so tap: " << tongSoTap << " tap | Chiet khau tron bo: "
         << (tiLeGiamTronBo * 100.0) << "%" << endl;
    cout << " Gia thue tron bo/thang: " << giaThueTronBo
         << " VND | Gia ban sau giam: " << calculateBundlePrice() << " VND" << endl;
}

// =====================================================================
// 7. LightNovel
// =====================================================================
LightNovel::LightNovel(string ma, string ten, int soLuong, ProductStatus tt,
                       string tg, string nxb, string tl,
                       int trang, string ngDich, double gThue, double gMua,
                       double phiTreHan, double phiDenBu)
    : BookProduct(ma, ten, gMua, soLuong, tt, tg, nxb, tl, phiTreHan, phiDenBu) {
    soTrang = (trang > 0) ? trang : 100;
    dichGia = ngDich.empty() ? "Chua ro" : ngDich;
    giaThue = (gThue >= 0.0) ? gThue : 0.0;
    giaMua = (gMua >= 0.0) ? gMua : 0.0;
}

int LightNovel::getPageCount() const { return soTrang; }
string LightNovel::getTranslator() const { return dichGia; }
double LightNovel::getRentalPrice() const { return giaThue; }
double LightNovel::getPurchasePrice() const { return giaMua; }

bool LightNovel::setPageCount(int trang) {
    if (trang <= 0) return false;
    soTrang = trang;
    return true;
}

bool LightNovel::setTranslator(const string& ngDich) {
    if (ngDich.empty()) return false;
    dichGia = ngDich;
    return true;
}

bool LightNovel::setRentalPrice(double gThue) {
    if (gThue < 0.0) return false;
    giaThue = gThue;
    return true;
}

bool LightNovel::setPurchasePrice(double gMua) {
    if (gMua < 0.0) return false;
    giaMua = gMua;
    giaCoSo = gMua;
    return true;
}

string LightNovel::getProductType() const {
    return "LightNovel";
}

double LightNovel::calculateRentalFee(int soThang) const {
    if (soThang <= 0) return 0.0;
    return giaThue * soThang;
}

double LightNovel::calculatePurchaseFee(int soLuong) const {
    if (soLuong <= 0) return 0.0;
    return giaMua * soLuong;
}

void LightNovel::display() const {
    BookProduct::display();
    cout << " So trang: " << soTrang << " | Dich gia: " << dichGia << endl;
    cout << " Gia thue/thang: " << giaThue
         << " VND | Gia mua/cuon: " << giaMua << " VND" << endl;
}

// =====================================================================
// 8. StandardComic
// =====================================================================
StandardComic::StandardComic(string ma, string ten, int soLuong, ProductStatus tt,
                             string tg, string nxb, string tl,
                             int tap, double gThue, double gMua, bool taiBan,
                             double phiTreHan, double phiDenBu)
    : ComicBook(ma, ten, soLuong, tt, tg, nxb, tl, tap, gThue, gMua, phiTreHan, phiDenBu) {
    laBanTaiBan = taiBan;
}

bool StandardComic::getIsReprint() const { return laBanTaiBan; }

bool StandardComic::setIsReprint(bool taiBan) {
    laBanTaiBan = taiBan;
    return true;
}

string StandardComic::getProductType() const {
    return "StandardComic";
}

void StandardComic::display() const {
    ComicBook::display();
    cout << " Phien ban in: " << (laBanTaiBan ? "Tai ban" : "In lan dau") << endl;
}

// =====================================================================
// 9. CollectorComic
// =====================================================================
CollectorComic::CollectorComic(string ma, string ten, int soLuong, ProductStatus tt,
                               string tg, string nxb, string tl,
                               int tap, double gThue, double gMua,
                               string anBan, double tienCoc, double giamHoiVien,
                               double phiTreHan, double phiDenBu)
    : ComicBook(ma, ten, soLuong, tt, tg, nxb, tl, tap, gThue, gMua, phiTreHan, phiDenBu) {
    maAnBan = anBan.empty() ? "STD-COLLECTOR" : anBan;
    tienCocThue = (tienCoc >= 0.0) ? tienCoc : 0.0;
    tiLeGiamHoiVien = (giamHoiVien >= 0.0 && giamHoiVien <= 0.5) ? giamHoiVien : 0.10;
}

string CollectorComic::getEditionCode() const { return maAnBan; }
double CollectorComic::getDepositFee() const { return tienCocThue; }

double CollectorComic::getDiscountRate() const {
    return tiLeGiamHoiVien;
}

double CollectorComic::calculateDiscount(double soTien) const {
    if (soTien <= 0.0) return 0.0;
    return soTien * tiLeGiamHoiVien;
}

double CollectorComic::getFinalPrice(double soTien) const {
    if (soTien <= 0.0) return 0.0;
    return soTien - calculateDiscount(soTien);
}

string CollectorComic::getProductType() const {
    return "CollectorComic";
}

double CollectorComic::calculateRentalFee(int soThang) const {
    if (soThang <= 0) return 0.0;
    return getFinalPrice(giaThue * soThang) + tienCocThue;
}

double CollectorComic::calculatePurchaseFee(int soLuong) const {
    if (soLuong <= 0) return 0.0;
    return getFinalPrice(giaMua * soLuong);
}

void CollectorComic::display() const {
    ComicBook::display();
    cout << " Ma an ban suu tam: " << maAnBan
         << " | Tien coc thue: " << tienCocThue
         << " VND | Uu dai hoi vien: " << (tiLeGiamHoiVien * 100.0) << "%" << endl;
}

// =====================================================================
// 10. GameProduct
// =====================================================================
GameProduct::GameProduct(string ma, string ten, double gia, int soLuong, ProductStatus tt,
                         string nph, int nguoiMin, int nguoiMax, int phutChoi, int tuoiMin,
                         double phiTreHan, double phiDenBu)
    : Product(ma, ten, gia, soLuong, tt, phiTreHan, phiDenBu) {
    nhaPhatHanh = nph.empty() ? "Chua ro" : nph;
    soNguoiToiThieu = (nguoiMin > 0) ? nguoiMin : 1;
    soNguoiToiDa = (nguoiMax >= soNguoiToiThieu) ? nguoiMax : soNguoiToiThieu;
    thoiGianChoi = (phutChoi > 0) ? phutChoi : 30;
    doTuoiToiThieu = (tuoiMin > 0) ? tuoiMin : 6;
}

string GameProduct::getPublisher() const { return nhaPhatHanh; }
int GameProduct::getMinPlayers() const { return soNguoiToiThieu; }
int GameProduct::getMaxPlayers() const { return soNguoiToiDa; }
int GameProduct::getPlayTime() const { return thoiGianChoi; }
int GameProduct::getMinAge() const { return doTuoiToiThieu; }

bool GameProduct::setPlayerRange(int nguoiMin, int nguoiMax) {
    if (nguoiMin <= 0 || nguoiMax < nguoiMin) return false;
    soNguoiToiThieu = nguoiMin;
    soNguoiToiDa = nguoiMax;
    return true;
}

bool GameProduct::setPlayTime(int phutChoi) {
    if (phutChoi <= 0) return false;
    thoiGianChoi = phutChoi;
    return true;
}

bool GameProduct::setMinAge(int tuoiMin) {
    if (tuoiMin <= 0) return false;
    doTuoiToiThieu = tuoiMin;
    return true;
}

bool GameProduct::checkPlayerLimit(int soNguoi) const {
    return (soNguoi >= soNguoiToiThieu && soNguoi <= soNguoiToiDa);
}

bool GameProduct::isAgeSuitable(int doTuoi) const {
    return doTuoi >= doTuoiToiThieu;
}

void GameProduct::display() const {
    Product::display();
    cout << " Nha phat hanh: " << nhaPhatHanh
         << " | So nguoi: " << soNguoiToiThieu << "-" << soNguoiToiDa
         << " | Thoi luong: " << thoiGianChoi << " | Do tuoi: " << doTuoiToiThieu << "+" << endl;
}

// =====================================================================
// 11. BoardGame
// =====================================================================
BoardGame::BoardGame(string ma, string ten, int soLuong, ProductStatus tt,
                     string nph, int nguoiMin, int nguoiMax, int phutChoi, int tuoiMin,
                     double giaGio, double phiTreHan, double phiDenBu)
    : GameProduct(ma, ten, giaGio, soLuong, tt, nph, nguoiMin, nguoiMax, phutChoi, tuoiMin, phiTreHan, phiDenBu) {
    giaThueTheoGio = (giaGio >= 0.0) ? giaGio : 0.0;
}

double BoardGame::getHourlyRate() const { return giaThueTheoGio; }

bool BoardGame::setHourlyRate(double giaGio) {
    if (giaGio < 0.0) return false;
    giaThueTheoGio = giaGio;
    giaCoSo = giaGio;
    return true;
}

string BoardGame::getProductType() const {
    return "BoardGame";
}

double BoardGame::calculateRentalFee(int soGio) const {
    if (soGio <= 0) return 0.0;
    return giaThueTheoGio * soGio;
}

double BoardGame::calculatePurchaseFee(int) const {
    return 0.0;
}

void BoardGame::display() const {
    GameProduct::display();
    cout << " Gia thue theo gio: " << giaThueTheoGio << " VND/gio (Chi cho thue)" << endl;
}

// =====================================================================
// 12. CardGame
// =====================================================================
CardGame::CardGame(string ma, string ten, int soLuong, ProductStatus tt,
                   string nph, int nguoiMin, int nguoiMax, int phutChoi, int tuoiMin,
                   int tongLaBai, string nhomThe, double giaGio,
                   double phiTreHan, double phiDenBu)
    : GameProduct(ma, ten, giaGio, soLuong, tt, nph, nguoiMin, nguoiMax, phutChoi, tuoiMin, phiTreHan, phiDenBu) {
    soLaBai = (tongLaBai > 0) ? tongLaBai : 52;
    nhomTheBai = nhomThe.empty() ? "Pho thong" : nhomThe;
    giaThueTheoGio = (giaGio >= 0.0) ? giaGio : 0.0;
}

int CardGame::getCardCount() const { return soLaBai; }
string CardGame::getCategory() const { return nhomTheBai; }
double CardGame::getHourlyRate() const { return giaThueTheoGio; }

bool CardGame::setHourlyRate(double giaGio) {
    if (giaGio < 0.0) return false;
    giaThueTheoGio = giaGio;
    giaCoSo = giaGio;
    return true;
}

double CardGame::getDiscountRate() const {
    return 0.10;
}

double CardGame::calculateDiscount(double soTien) const {
    if (soTien <= 0.0) return 0.0;
    return soTien * getDiscountRate();
}

double CardGame::getFinalPrice(double soTien) const {
    if (soTien <= 0.0) return 0.0;
    return soTien - calculateDiscount(soTien);
}

string CardGame::getProductType() const {
    return "CardGame";
}

double CardGame::calculateRentalFee(int soGio) const {
    if (soGio <= 0) return 0.0;
    double tongGoc = giaThueTheoGio * soGio;
    return (soGio >= 3) ? getFinalPrice(tongGoc) : tongGoc;
}

double CardGame::calculatePurchaseFee(int) const {
    return 0.0;
}

void CardGame::display() const {
    GameProduct::display();
    cout << " So la bai: " << soLaBai << " | Nhom: " << nhomTheBai
         << " | Gia thue: " << giaThueTheoGio << " VND/gio (Giam 10% khi thue >= 3h)" << endl;
}

// =====================================================================
// 13. StrategyBoardGame
// =====================================================================
StrategyBoardGame::StrategyBoardGame(string ma, string ten, int soLuong, ProductStatus tt,
                                     string nph, int nguoiMin, int nguoiMax, int phutChoi, int tuoiMin,
                                     double giaGio, int mucDoKho, double phiHD,
                                     double phiTreHan, double phiDenBu)
    : BoardGame(ma, ten, soLuong, tt, nph, nguoiMin, nguoiMax, phutChoi, tuoiMin, giaGio, phiTreHan, phiDenBu) {
    doKho = (mucDoKho >= 1 && mucDoKho <= 5) ? mucDoKho : 3;
    phiHuongDan = (phiHD >= 0.0) ? phiHD : 0.0;
}

int StrategyBoardGame::getComplexityLevel() const { return doKho; }
double StrategyBoardGame::getGuideFee() const { return phiHuongDan; }

string StrategyBoardGame::getProductType() const {
    return "StrategyBoardGame";
}

double StrategyBoardGame::calculateRentalFee(int soGio) const {
    if (soGio <= 0) return 0.0;
    double tongTien = giaThueTheoGio * soGio;
    if (doKho >= 4) {
        tongTien += phiHuongDan;
    }
    return tongTien;
}

void StrategyBoardGame::display() const {
    BoardGame::display();
    cout << " Do kho: " << doKho << "/5 | Phi huong dan (do kho >= 4): "
         << phiHuongDan << " VND" << endl;
}

// =====================================================================
// 14. PartyBoardGame
// =====================================================================
PartyBoardGame::PartyBoardGame(string ma, string ten, int soLuong, ProductStatus tt,
                               string nph, int nguoiMin, int nguoiMax, int phutChoi, int tuoiMin,
                               double giaGio, bool theoDoi, double giamNhom,
                               double phiTreHan, double phiDenBu)
    : BoardGame(ma, ten, soLuong, tt, nph, nguoiMin, nguoiMax, phutChoi, tuoiMin, giaGio, phiTreHan, phiDenBu) {
    choiTheoDoi = theoDoi;
    tiLeGiamNhom = (giamNhom >= 0.0 && giamNhom <= 0.5) ? giamNhom : 0.15;
}

bool PartyBoardGame::isTeamBased() const { return choiTheoDoi; }

double PartyBoardGame::getDiscountRate() const {
    return tiLeGiamNhom;
}

double PartyBoardGame::calculateDiscount(double soTien) const {
    if (soTien <= 0.0) return 0.0;
    return soTien * tiLeGiamNhom;
}

double PartyBoardGame::getFinalPrice(double soTien) const {
    if (soTien <= 0.0) return 0.0;
    return soTien - calculateDiscount(soTien);
}

string PartyBoardGame::getProductType() const {
    return "PartyBoardGame";
}

double PartyBoardGame::calculateRentalFee(int soGio) const {
    if (soGio <= 0) return 0.0;
    double tongGoc = giaThueTheoGio * soGio;
    return (soGio >= 2) ? getFinalPrice(tongGoc) : tongGoc;
}

void PartyBoardGame::display() const {
    BoardGame::display();
    cout << " Choi theo doi: " << (choiTheoDoi ? "Co" : "Khong")
         << " | Uu dai nhom (>= 2h): " << (tiLeGiamNhom * 100.0) << "%" << endl;
}

// =====================================================================
// 15. AccessoryProduct
// =====================================================================
AccessoryProduct::AccessoryProduct(string ma, string ten, double gia, int soLuong, ProductStatus tt,
                                   string hang, string vl, int thangBH,
                                   double phiTreHan, double phiDenBu)
    : Product(ma, ten, gia, soLuong, tt, phiTreHan, phiDenBu) {
    thuongHieu = hang.empty() ? "Chua ro" : hang;
    chatLieu = vl.empty() ? "Chua ro" : vl;
    soThangBaoHanh = (thangBH >= 0) ? thangBH : 0;
}

string AccessoryProduct::getBrand() const { return thuongHieu; }
string AccessoryProduct::getMaterial() const { return chatLieu; }
int AccessoryProduct::getWarrantyMonths() const { return soThangBaoHanh; }

bool AccessoryProduct::setBrand(const string& hang) {
    if (hang.empty()) return false;
    thuongHieu = hang;
    return true;
}

bool AccessoryProduct::setMaterial(const string& vl) {
    if (vl.empty()) return false;
    chatLieu = vl;
    return true;
}

bool AccessoryProduct::setWarrantyMonths(int thangBH) {
    if (thangBH < 0) return false;
    soThangBaoHanh = thangBH;
    return true;
}

bool AccessoryProduct::hasWarranty() const {
    return soThangBaoHanh > 0;
}

double AccessoryProduct::calculateRentalFee(int) const {
    return 0.0;
}

void AccessoryProduct::display() const {
    Product::display();
    cout << " Thuong hieu: " << thuongHieu << " | Chat lieu: " << chatLieu
         << " | Bao hanh: " << soThangBaoHanh << " thang" << endl;
}

// =====================================================================
// 16. CardSleeve
// =====================================================================
CardSleeve::CardSleeve(string ma, string ten, double gia, int soLuong, ProductStatus tt,
                       string hang, string vl, int thangBH,
                       string kichThuoc, int soLaGoi,
                       double phiTreHan, double phiDenBu)
    : AccessoryProduct(ma, ten, gia, soLuong, tt, hang, vl, thangBH, phiTreHan, phiDenBu) {
    kichThuocBoc = kichThuoc.empty() ? "63.5x88mm" : kichThuoc;
    soLaMoiGoi = (soLaGoi > 0) ? soLaGoi : 50;
}

string CardSleeve::getSleeveSize() const { return kichThuocBoc; }
int CardSleeve::getPackCount() const { return soLaMoiGoi; }

bool CardSleeve::setSleeveSize(const string& kichThuoc) {
    if (kichThuoc.empty()) return false;
    kichThuocBoc = kichThuoc;
    return true;
}

bool CardSleeve::setPackCount(int soLaGoi) {
    if (soLaGoi <= 0) return false;
    soLaMoiGoi = soLaGoi;
    return true;
}

string CardSleeve::getProductType() const {
    return "CardSleeve";
}

double CardSleeve::calculatePurchaseFee(int soGoi) const {
    if (soGoi <= 0) return 0.0;
    return giaCoSo * soGoi;
}

void CardSleeve::display() const {
    AccessoryProduct::display();
    cout << " Kich thuoc boc: " << kichThuocBoc << " | Quy cach: " << soLaMoiGoi << " la/goi" << endl;
    cout << " Gia ban: " << giaCoSo << " VND/goi (Chi ban dut)" << endl;
}

// =====================================================================
// 17. DiceSet
// =====================================================================
DiceSet::DiceSet(string ma, string ten, double gia, int soLuong, ProductStatus tt,
                 string hang, string vl, int thangBH,
                 int soVien, string loaiVien,
                 double phiTreHan, double phiDenBu)
    : AccessoryProduct(ma, ten, gia, soLuong, tt, hang, vl, thangBH, phiTreHan, phiDenBu) {
    soVienXucXac = (soVien > 0) ? soVien : 6;
    loaiXucXac = loaiVien.empty() ? "Tieu chuan" : loaiVien;
}

int DiceSet::getDiceCount() const { return soVienXucXac; }
string DiceSet::getDiceType() const { return loaiXucXac; }

bool DiceSet::setDiceCount(int soVien) {
    if (soVien <= 0) return false;
    soVienXucXac = soVien;
    return true;
}

bool DiceSet::setDiceType(const string& loaiVien) {
    if (loaiVien.empty()) return false;
    loaiXucXac = loaiVien;
    return true;
}

string DiceSet::getProductType() const {
    return "DiceSet";
}

double DiceSet::calculatePurchaseFee(int soBo) const {
    if (soBo <= 0) return 0.0;
    return giaCoSo * soBo;
}

void DiceSet::display() const {
    AccessoryProduct::display();
    cout << " So vien: " << soVienXucXac << " | Loai xuc xac: " << loaiXucXac << endl;
    cout << " Gia ban: " << giaCoSo << " VND/bo (Chi ban dut)" << endl;
}
