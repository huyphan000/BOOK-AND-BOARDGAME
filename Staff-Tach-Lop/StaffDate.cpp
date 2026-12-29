#include "StaffDate.h"
#include "StaffException.h"
#include <ctime>
#include <iomanip>
#include <sstream>

using namespace std;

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
