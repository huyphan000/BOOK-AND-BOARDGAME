#include "Date.h"

// isLeap: Kiểm tra năm nhuận
bool Date::isLeap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

// daysInMonth: Trả về số ngày tối đa của tháng m trong năm y
int Date::daysInMonth(int m, int y) {
    if (m == 4 || m == 6 || m == 9 || m == 11) return 30;
    if (m == 2) {
        if (isLeap(y)) return 29;
        else return 28;
    }
    return 31;
}

// isValid: Kiểm tra ngày/tháng/năm có tồn tại hợp lệ không
bool Date::isValid(int d, int m, int y) {
    return y > 0 && m >= 1 && m <= 12 && d >= 1 && d <= daysInMonth(m, y);
}

// Date (Constructor): Khởi tạo ngày tháng và kiểm tra tính hợp lệ
Date::Date(int d, int m, int y) {
    if (y > 0) year = y;
    else year = 2026;

    if (m >= 1 && m <= 12) month = m;
    else month = 1;

    if (d >= 1 && d <= daysInMonth(month, year)) day = d;
    else day = 1;
}

int Date::getMonth() const { return month; }

// isOnOrAfter: Kiểm tra ngày này có lớn hơn hoặc bằng ngày o không
bool Date::isOnOrAfter(const Date& o) const {
    if (year != o.year) return year > o.year;
    if (month != o.month) return month > o.month;
    return day >= o.day;
}

// toString: Chuyển ngày thành chuỗi "dd/mm/yyyy"
string Date::toString() const {
    string dStr = to_string(day);
    if (day < 10) dStr = "0" + dStr;
    string mStr = to_string(month);
    if (month < 10) mStr = "0" + mStr;
    return dStr + "/" + mStr + "/" + to_string(year);
}

// display: In ngày tháng ra màn hình
void Date::display() const {
    cout << toString();
}
