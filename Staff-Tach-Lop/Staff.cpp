#include "Staff.h"
#include "StaffUtils.h"
#include <cmath>
#include <iomanip>
#include <limits>
#include <map>
#include <sstream>

using namespace std;

using namespace staff_utils;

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
