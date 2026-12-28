// ============================================================================
// FeedbackManager.cpp — Cài đặt chi tiết lớp quản lý đa hình FeedbackManager
// ============================================================================
#include "FeedbackManager.h"    // Nhúng khai báo lớp FeedbackManager
#include "FeedbackException.h"  // Nhúng ngoại lệ DuplicateFeedbackException
#include "RewardSystem.h"       // Nhúng hệ thống tính điểm thưởng & quy đổi Voucher

// Nhúng đầy đủ 8 lớp con tại cửa hàng để hàm loadFromFile() dựng lại đúng đối tượng từ nhãn tag
#include "BoardGameRentalFeedback.h"
#include "BuybackFeedback.h"
#include "CafeDrinkFeedback.h"
#include "ComicPurchaseFeedback.h"
#include "ComicRentalFeedback.h"
#include "MembershipFeedback.h"
#include "SupportFeedback.h"
#include "TableSessionFeedback.h"

#include <algorithm>  // Dùng hàm sort() để sắp xếp bảng xếp hạng & Top hữu ích
#include <cctype>     // Dùng tolower() chuyển chữ HOA thành chữ thường khi tìm kiếm
#include <cmath>      // Dùng fabs() tính trị tuyệt đối độ lệch điểm để bắt đánh giá bất thường
#include <exception>  // Dùng lớp std::exception để bắt mọi ngoại lệ khi đọc file
#include <fstream>    // Dùng ofstream (ghi file) và ifstream (đọc file)
#include <iomanip>    // Dùng fixed, setprecision(2) để làm tròn 2 số thập phân
#include <iostream>   // Dùng cout
#include <map>        // Dùng map gom nhóm điểm trung bình theo từng sản phẩm

using namespace std;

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
