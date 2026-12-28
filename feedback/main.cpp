// ============================================================================
// feedback/main.cpp — Chương trình chạy ĐỘC LẬP ngay bên trong thư mục feedback/
// Cách biên dịch & chạy bằng terminal trong thư mục feedback/:
//   g++ -std=c++11 *.cpp -o feedback_app.exe
//   .\feedback_app.exe
// ============================================================================

// Nhúng đầy đủ 8 lớp con tại cửa hàng + lớp ngoại lệ + lớp quản lý FeedbackManager
#include "BoardGameRentalFeedback.h"
#include "BuybackFeedback.h"
#include "CafeDrinkFeedback.h"
#include "ComicPurchaseFeedback.h"
#include "ComicRentalFeedback.h"
#include "FeedbackException.h"
#include "FeedbackManager.h"
#include "MembershipFeedback.h"
#include "SupportFeedback.h"
#include "TableSessionFeedback.h"

#include <exception>  // Dùng std::exception để bắt ngoại lệ trong khối try - catch (Lesson 6)
#include <iostream>   // Dùng cin, cout để giao tiếp với người dùng
#include <string>     // Dùng string

using namespace std;

// ============================================================================
// CÁC HÀM PHỤ NHẬP DỮ LIỆU AN TOÀN (TRÁNH TRÔI LỆNH / NHẬP CHỮ VÀO Ô SỐ)
// ============================================================================

// Đọc 1 dòng văn bản từ bàn phím; nếu allowEmpty == false thì bắt nhập lại khi bỏ trống
string readLine(const string& prompt, bool allowEmpty = false) {
    string text;
    while (true) {
        cout << prompt;                  // In lời nhắc nhập liệu
        getline(cin, text);              // Đọc trọn cả dòng (kể cả khoảng trắng)
        if (allowEmpty || !text.empty()) {
            return text;                 // Hợp lệ -> trả về chuỗi vừa nhập
        }
        cout << "  -> Khong duoc de trong! Vui long nhap lai.\n";
    }
}

// Đọc 1 số nguyên nằm trong đoạn [minVal, maxVal]; nhập chữ hoặc ngoài đoạn sẽ tự xóa lỗi và hỏi lại
int readInt(const string& prompt, int minVal, int maxVal) {
    int value = 0;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal && value <= maxVal) {
            cin.ignore(10000, '\n');     // Xóa ký tự Enter còn sót trong bộ đệm để không trôi getline()
            return value;
        }
        cout << "  -> Khong hop le! Nhap so tu " << minVal << " den " << maxVal << ".\n";
        cin.clear();                     // Xóa cờ lỗi của cin nếu người dùng lỡ nhập chữ cái
        cin.ignore(10000, '\n');         // Bỏ hết phần nhập sai trên dòng đó
    }
}

// Đọc giá trị Có/Không (1 = true, 0 = false) bằng cách tái sử dụng readInt()
bool readBool(const string& prompt) {
    return readInt(prompt + " (1 = Co, 0 = Khong): ", 0, 1) == 1;
}

// Hàm nhập 5 thông tin chung của mọi đánh giá và đóng gói vào struct FeedbackInfo
FeedbackInfo inputBaseInfo() {
    string id = readLine("Ma danh gia (vd: FB01): ");
    string reviewer = readLine("Ten khach hang: ");
    string target = readLine("Ten san pham / Chi nhanh / Dich vu: ");
    int rating = readInt("Danh gia tong quan (1-5 sao): ", 1, 5);
    string comment = readLine("Binh luan (Enter de bo qua): ", true);
    return FeedbackInfo{id, reviewer, target, rating, comment};
}

// ============================================================================
// NẠP NHANH 9 DỮ LIỆU MẪU (Phủ đủ cả 8 lớp con tại cửa hàng + 1 mẫu bất thường)
// Dùng từ khóa `new` cấp phát động trên Heap và giao con trỏ cho `manager` quản lý
// ============================================================================
void loadSampleData(FeedbackManager& manager) {
    int added = 0;  // Đếm số mẫu nạp thêm thành công (tự bỏ qua nếu bấm nạp lại bị trùng ID)

    // Mẫu 1 (Lớp con 1): Mua truyện tranh bản sưu tầm
    try {
        Feedback* fb1 = new ComicPurchaseFeedback(
            FeedbackInfo{"FB01", "Nguyen Minh An", "One Piece Vol. 100", 5, "In sac net, dong goi cuc ky can than!"},
            5, 5, 5, true);
        fb1->markHelpful();  // Giả lập 3 lượt vote hữu ích
        fb1->markHelpful();
        fb1->markHelpful();
        fb1->replyByStore("Cam on ban An da ung ho ban suu tam!");
        if (manager.addFeedback(fb1)) ++added;
    } catch (const exception&) {}

    // Mẫu 2 (Lớp con 2 - Nhánh Rental): Thuê truyện tranh có báo hỏng -> mức Critical
    try {
        Feedback* fb2 = new ComicRentalFeedback(
            FeedbackInfo{"FB02", "Tran Gia Bao", "Doraemon Vol. 1", 2, "Trang 42 bi rach nhe gan gay sach."},
            7, true, 1, true, "Rach trang 42 gan gay");
        fb2->markHelpful();
        if (manager.addFeedback(fb2)) ++added;
    } catch (const exception&) {}

    // Mẫu 3 (Lớp con 3 - Nhánh Rental): Thuê Board Game bị thiếu quân cờ -> mức Critical
    try {
        Feedback* fb3 = new BoardGameRentalFeedback(
            FeedbackInfo{"FB03", "Le Thu Ha", "Catan Base Game", 3, "Choi vui nhung bi thieu quan trong hop."},
            3, true, 3, 4, "1 xuc xac, 2 nha do");
        fb3->markHelpful();
        fb3->markHelpful();
        if (manager.addFeedback(fb3)) ++added;
    } catch (const exception&) {}

    // Mẫu 4 (Lớp con 3 - Nhánh Rental): Thuê cùng bộ Catan nhưng đánh giá 5 sao (để test tính điểm TB xếp hạng)
    try {
        Feedback* fb4 = new BoardGameRentalFeedback(
            FeedbackInfo{"FB04", "Vo Thanh Nam", "Catan Base Game", 5, "Hop moi tinh, du 100% linh kien, luat de hieu!"},
            4, true, 5, 5, "");
        if (manager.addFeedback(fb4)) ++added;
    } catch (const exception&) {}

    // Mẫu 5 (Lớp con 4): Thu mua truyện cũ (Buyback)
    try {
        Feedback* fb5 = new BuybackFeedback(
            FeedbackInfo{"FB05", "Pham Quoc Dung", "Conan Vol. 1-20", 4, "Gia thu mua hop ly, duyet nhanh."},
            "Comic Set", 4, 5, true);
        if (manager.addFeedback(fb5)) ++added;
    } catch (const exception&) {}

    // Mẫu 6 (Lớp con 5 - Nhánh Service): Chơi tại bàn / Cafe chờ bàn 35 phút -> mức High
    try {
        Feedback* fb6 = new TableSessionFeedback(
            FeedbackInfo{"FB06", "Hoang Khanh Vy", "Chi nhanh Quan 1", 3, "Quan dep nhung cuoi tuan cho ban hoi lau."},
            "B04", 4, 5, 35);
        if (manager.addFeedback(fb6)) ++added;
    } catch (const exception&) {}

    // Mẫu 7 (Lớp con 6 - Nhánh Service): Hội viên VIP không gia hạn -> mức High để chăm sóc lại
    try {
        Feedback* fb7 = new MembershipFeedback(
            FeedbackInfo{"FB07", "Nguyen Minh An", "Goi Hoi Vien Quan 1", 3, "Mien coc rat tien nhung it uu dai giam gia truyen moi."},
            4, 10, "VIP", 2, false);
        if (manager.addFeedback(fb7)) ++added;
    } catch (const exception&) {}

    // Mẫu 8 (Lớp con 7 - Nhánh Service): Quầy Cafe — cố tình tạo lệch điểm (sao gốc=1 nhưng điểm con=5) để demo Mục 11!
    try {
        Feedback* fb8 = new CafeDrinkFeedback(
            FeedbackInfo{"FB08", "Le Thu Ha", "Quay Cafe Quan 1", 1, "Tra dao rat ngon, gia sinh vien, ra nuoc nhanh!"},
            5, 5, "Tra dao cam sa", 5, 5);
        fb8->markHelpful();
        if (manager.addFeedback(fb8)) ++added;
    } catch (const exception&) {}

    // Mẫu 9 (Lớp con 8 - Nhánh Service): Hỗ trợ đổi trả tại quầy chưa xử lý xong -> mức Critical
    try {
        Feedback* fb9 = new SupportFeedback(
            FeedbackInfo{"FB09", "Tran Gia Bao", "Quay Ho Tro Quan 1", 2, "Doi cuon truyen loi in ma phai cho hen ngay hom sau."},
            4, 25, "Doi truyen loi in", 2, false);
        if (manager.addFeedback(fb9)) ++added;
    } catch (const exception&) {}

    cout << "=> Da nap thanh cong " << added << " danh gia mau cho du 8 loai (bo qua ma da ton tai).\n";
}

// ============================================================================
// MENU 1: THÊM ĐÁNH GIÁ MỚI TỪ BÀN PHÍM (Có try-catch bắt ngoại lệ — Lesson 6)
// ============================================================================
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
    if (type == 0) return;  // Người dùng chọn quay lại menu chính

    // Khối try-catch bắt các ngoại lệ tự định nghĩa (FeedbackException) khi nhập sai hoặc trùng ID
    try {
        FeedbackInfo info = inputBaseInfo();  // Nhập 5 trường thông tin chung
        Feedback* fb = nullptr;               // Con trỏ lớp cơ sở trỏ đến đối tượng lớp con sắp tạo

        if (type == 1) {                      // Tạo đối tượng Mua truyện tranh
            int printQ = readInt("Diem chat luong in (1-5): ", 1, 5);
            int packQ = readInt("Diem dong goi (1-5): ", 1, 5);
            int storyQ = readInt("Diem noi dung truyen (1-5): ", 1, 5);
            bool collector = readBool("Co phai ban suu tam (Collector)?");
            fb = new ComicPurchaseFeedback(info, printQ, packQ, storyQ, collector);
        } else if (type == 2) {               // Tạo đối tượng Thuê truyện tranh
            int days = readInt("So ngay thue (1-365): ", 1, 365);
            bool enough = readBool("Thoi gian thue co du doc khong?");
            int cond = readInt("Diem tinh trang sach (1-5): ", 1, 5);
            bool damaged = readBool("Co bao cao sach bi rach/hong khong?");
            string note = damaged ? readLine("Mo ta tinh trang hong: ") : "";
            fb = new ComicRentalFeedback(info, days, enough, cond, damaged, note);
        } else if (type == 3) {               // Tạo đối tượng Thuê Board Game
            int days = readInt("So ngay thue (1-365): ", 1, 365);
            bool enough = readBool("Thoi gian thue co du choi khong?");
            int completeQ = readInt("Diem do day du linh kien (1-5): ", 1, 5);
            int ruleQ = readInt("Diem luat choi de hieu (1-5): ", 1, 5);
            string missing = readLine("Linh kien bi thieu (Enter neu du): ", true);
            fb = new BoardGameRentalFeedback(info, days, enough, completeQ, ruleQ, missing);
        } else if (type == 4) {               // Tạo đối tượng Thu mua truyện cũ
            string kind = readLine("Loai do ban lai (vd: Comic Set): ");
            int priceQ = readInt("Diem gia thu mua hop ly (1-5): ", 1, 5);
            int staffQ = readInt("Diem thai do nhan vien (1-5): ", 1, 5);
            bool sellAgain = readBool("Khach co muon ban lai lan sau khong?");
            fb = new BuybackFeedback(info, kind, priceQ, staffQ, sellAgain);
        } else if (type == 5) {               // Tạo đối tượng Chơi tại bàn / Cafe
            string tableCode = readLine("Ma so ban (vd: B04): ");
            int gmQ = readInt("Diem Game Master huong dan (1-5): ", 1, 5);
            int ambienceQ = readInt("Diem khong gian quan (1-5): ", 1, 5);
            int waitMin = readInt("Thoi gian cho ban (phut): ", 0, 300);
            fb = new TableSessionFeedback(info, tableCode, gmQ, ambienceQ, waitMin);
        } else if (type == 6) {               // Tạo đối tượng Gói Hội viên
            string tier = readLine("Hang the hoi vien (vd: Thang / Quy / VIP): ");
            int staffQ = readInt("Diem thai do nhan vien lam the (1-5): ", 1, 5);
            int waitMin = readInt("Thoi gian cho kich hoat the (phut): ", 0, 180);
            int benefitQ = readInt("Diem hai long quyen loi uu dai (1-5): ", 1, 5);
            bool renew = readBool("Khach co muon gia han the ky sau khong?");
            fb = new MembershipFeedback(info, staffQ, waitMin, tier, benefitQ, renew);
        } else if (type == 7) {               // Tạo đối tượng Đồ uống & Snack tại quầy Cafe
            string item = readLine("Ten mon nuoc / snack (vd: Tra dao cam sa): ");
            int staffQ = readInt("Diem thai do phuc vu / pha che (1-5): ", 1, 5);
            int waitMin = readInt("Thoi gian cho ra mon (phut): ", 0, 120);
            int tasteQ = readInt("Diem huong vi do uong/snack (1-5): ", 1, 5);
            int priceQ = readInt("Diem gia ca hop ly (1-5): ", 1, 5);
            fb = new CafeDrinkFeedback(info, staffQ, waitMin, item, tasteQ, priceQ);
        } else if (type == 8) {               // Tạo đối tượng Hỗ trợ đổi trả tại quầy
            string issue = readLine("Loai ho tro (vd: Doi truyen loi / Bu linh kien): ");
            int staffQ = readInt("Diem thai do nhan vien xu ly (1-5): ", 1, 5);
            int waitMin = readInt("Thoi gian cho giai quyet (phut): ", 0, 180);
            int fairQ = readInt("Diem muc do xu ly thoa dang (1-5): ", 1, 5);
            bool resolved = readBool("Co giai quyet xong ngay tai quay khong?");
            fb = new SupportFeedback(info, staffQ, waitMin, issue, fairQ, resolved);
        }

        // Đưa đối tượng vừa `new` vào manager quản lý và báo số điểm thưởng khách vừa tích được
        if (manager.addFeedback(fb)) {
            cout << "=> Da them danh gia thanh cong! (Thuong +" << fb->calculateRewardPoints() << " diem)\n";
        }
    } catch (const FeedbackException& e) {    // Bắt riêng các ngoại lệ nghiệp vụ do ta tự định nghĩa
        cout << "=> [NGOAI LE FEEDBACK] " << e.what() << "\n";
    } catch (const exception& e) {            // Bắt dự phòng các ngoại lệ chuẩn khác của C++
        cout << "=> [NGOAI LE] " << e.what() << "\n";
    }
}

// ============================================================================
// MENU 3: TƯƠNG TÁC THEO MÃ ID (PHẢN HỒI / ĐÓNG SỰ CỐ / VOTE / SỬA / XÓA)
// ============================================================================
void menuInteractFeedback(FeedbackManager& manager) {
    string id = readLine("Nhap ma danh gia can tim: ");
    Feedback* fb = manager.findById(id);      // Tìm đối tượng theo ID
    if (fb == nullptr) {                      // Không tìm thấy -> thông báo và quay lại
        cout << "=> Khong tim thay danh gia ma #" << id << ".\n";
        return;
    }

    cout << "\n";
    fb->display();                            // In chi tiết bài đánh giá vừa tìm được

    cout << "\n1. Cua hang phan hoi binh luan\n";
    cout << "2. Danh dau da giai quyet su co (Resolve)\n";
    cout << "3. Binh chon danh gia huu ich (+1 vote)\n";
    cout << "4. Sua noi dung binh luan (Update)\n";
    cout << "5. Xoa danh gia nay (Chuyen vao Thung rac de co the Hoan tac)\n";
    cout << "0. Quay lai\n";

    int sub = readInt("Chon thao tac (0-5): ", 0, 5);
    try {
        if (sub == 1) {                       // Lưu câu trả lời của cửa hàng
            string reply = readLine("Nhap noi dung phan hoi cua cua hang: ");
            fb->replyByStore(reply);
            cout << "=> Da luu phan hoi!\n";
        } else if (sub == 2) {                // Đóng sự cố kèm ghi chú kết quả xử lý
            string note = readLine("Nhap ghi chu ket qua xu ly: ");
            if (manager.resolveFeedback(id, note)) {
                cout << "=> Da dong su co thanh cong!\n";
            } else {
                cout << "=> Khong the dong (danh gia nay da duoc giai quyet truoc do).\n";
            }
        } else if (sub == 3) {                // Cộng thêm 1 lượt bình chọn hữu ích
            fb->markHelpful();
            cout << "=> Da tang vote! Hien tai co " << fb->getHelpfulVotes() << " vote(s).\n";
        } else if (sub == 4) {                // Cập nhật lại bình luận mới (CRUD - Update)
            string newComment = readLine("Nhap noi dung binh luan moi: ");
            fb->setComment(newComment);
            cout << "=> Da cap nhat binh luan!\n";
        } else if (sub == 5) {                // Xóa mềm: đẩy vào thùng rác trash_ để có thể Undo
            if (manager.removeFeedback(id)) {
                cout << "=> Da chuyen danh gia #" << id
                     << " vao Thung rac (chon muc 12 de Hoan tac neu xoa nham).\n";
            }
        }
    } catch (const exception& e) {
        cout << "=> [NGOAI LE] " << e.what() << "\n";
    }
}

// ============================================================================
// MENU 4: TÌM KIẾM & LỌC ĐA TIÊU CHÍ
// ============================================================================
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
        manager.displayByTarget(kw);          // Tìm gần đúng theo từ khóa
    } else if (sub == 2) {
        cout << "  1=COMIC_PURCHASE | 2=COMIC_RENTAL | 3=BG_RENTAL  | 4=BUYBACK\n";
        cout << "  5=TABLE_SESSION  | 6=MEMBERSHIP   | 7=CAFE_DRINK | 8=SUPPORT\n";
        int t = readInt("Chon loai (1-8): ", 1, 8);
        // Mảng ánh xạ số menu (1..8) sang đúng chuỗi nhãn tag của từng lớp con
        const string tags[] = {"", "COMIC_PURCHASE", "COMIC_RENTAL", "BG_RENTAL",
                               "BUYBACK", "TABLE_SESSION", "MEMBERSHIP", "CAFE_DRINK", "SUPPORT"};
        cout << "\n";
        manager.displayByTag(tags[t]);        // Lọc theo nhãn loại
    } else if (sub == 3) {
        cout << "\n";
        manager.displayLowRated(2.5);         // Lọc đánh giá <= 2.5 điểm
    }
}

// ============================================================================
// MENU 12: QUẢN LÝ THÙNG RÁC & HOÀN TÁC XÓA (UNDO DELETE)
// ============================================================================
void menuTrashManager(FeedbackManager& manager) {
    cout << "\n--- THUNG RAC & HOAN TAC XOA (Dang co " << manager.getTrashCount() << " muc) ---\n";
    cout << "1. Hoan tac xoa gan nhat (Undo Delete)\n";
    cout << "2. Don sach thung rac (Xoa vinh vien & giai phong bo nho)\n";
    cout << "0. Quay lai\n";

    int sub = readInt("Chon thao tac (0-2): ", 0, 2);
    try {
        if (sub == 1) {                       // Khôi phục mục vừa xóa sau cùng
            if (manager.undoLastDelete()) {
                cout << "=> Da khoi phuc thanh cong danh gia vua xoa gan nhat!\n";
            } else {
                cout << "=> Thung rac dang rong, khong co gi de hoan tac.\n";
            }
        } else if (sub == 2) {                // Xóa vĩnh viễn toàn bộ thùng rác (gọi `delete`)
            int freed = manager.emptyTrash();
            cout << "=> Da xoa vinh vien " << freed << " danh gia trong thung rac.\n";
        }
    } catch (const exception& e) {
        cout << "=> [NGOAI LE] " << e.what() << "\n";
    }
}

// ============================================================================
// HÀM MAIN CHÍNH — VÒNG LẶP MENU TƯƠNG TÁC
// ============================================================================
int main() {
    FeedbackManager manager;                       // Đối tượng quản lý (hết hàm main tự gọi ~FeedbackManager() dọn RAM!)
    const string dataFile = "feedback_data.txt";   // Tên file văn bản dùng để lưu / đọc lại dữ liệu
    const string csvFile = "feedback_report.csv";  // Tên file CSV dùng để xuất mở bằng Excel

    while (true) {                                 // Lặp liên tục cho tới khi người dùng chọn 0 để thoát
        cout << "\n================ QUAN LY DANH GIA CUA HANG ================\n";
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
        cout << "0.  Thoat chuong trinh\n";
        cout << "===========================================================\n";

        int choice = readInt("Nhap lua chon cua ban (0-13): ", 0, 13);

        if (choice == 0) {                         // Thoát vòng lặp -> kết thúc hàm main & tự giải phóng bộ nhớ
            cout << "Tam biet!\n";
            break;
        } else if (choice == 1) {
            menuAddFeedback(manager);              // Gọi menu thêm đánh giá mới
        } else if (choice == 2) {
            cout << "\n";
            manager.displayAll();                  // Hiển thị toàn bộ danh sách
        } else if (choice == 3) {
            menuInteractFeedback(manager);         // Tìm theo ID để thao tác
        } else if (choice == 4) {
            menuSearchAndFilter(manager);          // Tìm kiếm & lọc đa tiêu chí
        } else if (choice == 5) {
            cout << "\n";
            manager.displayUrgentIssues();         // Xem sự cố cần xử lý gấp
        } else if (choice == 6) {
            cout << "\n";
            manager.displayTargetRanking();        // Xem bảng xếp hạng sản phẩm/chi nhánh
            cout << "\n";
            manager.displayTopHelpful(3);          // Xem Top 3 đánh giá hữu ích nhất
        } else if (choice == 7) {
            cout << "\n";
            manager.displaySummaryReport();        // Xem báo cáo tổng quan + biểu đồ phân bố sao
        } else if (choice == 8) {
            int sub = readInt("1 = Luu file | 2 = Doc file | 0 = Huy: ", 0, 2);
            if (sub == 1) {                        // Ghi danh sách xuống feedback_data.txt
                cout << (manager.saveToFile(dataFile)
                             ? "=> Da luu du lieu thanh cong!\n"
                             : "=> Loi: Khong mo duoc file de ghi.\n");
            } else if (sub == 2) {                 // Đọc lại dữ liệu từ feedback_data.txt
                int loaded = manager.loadFromFile(dataFile);
                if (loaded >= 0) {
                    cout << "=> Da nap thanh cong " << loaded << " danh gia tu file.\n";
                } else {
                    cout << "=> Loi: Khong tim thay file " << dataFile << ".\n";
                }
            }
        } else if (choice == 9) {                  // Xuất file CSV mở trực tiếp bằng Excel
            if (manager.exportToCSV(csvFile)) {
                cout << "=> Da xuat bao cao ra file '" << csvFile
                     << "'! Ban co the mo truc tiep bang Excel.\n";
            } else {
                cout << "=> Loi: Khong the tao file CSV.\n";
            }
        } else if (choice == 10) {
            cout << "\n";
            manager.displayRewardBoard();          // Xem bảng tích điểm & quy đổi Voucher
        } else if (choice == 11) {
            cout << "\n";
            manager.displaySuspiciousFeedbacks();  // Quét đánh giá lệch điểm / nghi spam
        } else if (choice == 12) {
            menuTrashManager(manager);             // Quản lý thùng rác & Hoàn tác xóa
        } else if (choice == 13) {
            loadSampleData(manager);               // Nạp nhanh 9 dữ liệu mẫu đủ 8 loại
        }
    }

    return 0;  // Kết thúc chương trình thành công (Destructor của manager tự động dọn sạch RAM)
}
