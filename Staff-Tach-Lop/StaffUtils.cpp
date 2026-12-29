#include "StaffUtils.h"
#include <cmath>
#include <limits>

using namespace std;

namespace staff_utils {
    string trimmed(const string& text) {
        const auto first = text.find_first_not_of(" \t\r\n");
        if (first == string::npos) return "";
        return text.substr(first, text.find_last_not_of(" \t\r\n") - first + 1);
    }

    bool validPhone(const string& phone) {
        return phone.size() == STAFF_PHONE_LENGTH && phone[0] == '0'
            && phone.find_first_not_of("0123456789") == string::npos;
    }

    void checkMoneyValue(double amount) {
        const double limit = static_cast<double>((numeric_limits<long long>::max)());
        if (!isfinite(amount) || amount <= -limit || amount >= limit)
            throw StaffException("Số tiền phải hữu hạn và nằm trong giới hạn lưu trữ");
    }

    void validate(ShiftType shift) {
        if (shift != ShiftType::Morning && shift != ShiftType::Afternoon && shift != ShiftType::Evening)
            throw StaffException("Ca làm việc không hợp lệ");
    }

    void validate(StoreArea area) {
        if (area != StoreArea::Comics && area != StoreArea::Boardgames && area != StoreArea::General)
            throw StaffException("Khu vực làm việc không hợp lệ");
    }
}

string toString(ShiftType shift) {
    switch (shift) {
    case ShiftType::Morning:   return "Ca sáng (7h-12h)";
    case ShiftType::Afternoon: return "Ca chiều (12h-17h)";
    case ShiftType::Evening:   return "Ca tối (17h-22h)";
    }
    return "Không xác định";
}

string toString(StoreArea area) {
    switch (area) {
    case StoreArea::Comics:     return "Truyện tranh";
    case StoreArea::Boardgames: return "Boardgame";
    case StoreArea::General:    return "Tổng hợp";
    }
    return "Không xác định";
}
