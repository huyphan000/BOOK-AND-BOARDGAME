#include "Customer.h"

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
