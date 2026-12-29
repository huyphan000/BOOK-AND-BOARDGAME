#pragma once

#include "Staff.h"
#include <cstddef>

using namespace std;

// Các quy tắc dùng chung cho phần nhập liệu và các lớp nhân viên.
namespace staff_utils {
    constexpr size_t STAFF_MAX_NAME_BYTES = 100;
    constexpr size_t STAFF_PHONE_LENGTH = 10;
    constexpr int CASHIER_MAX_COUNTER = 10;
    constexpr double SALES_MIN_TARGET = 1000000;

    string trimmed(const string& text);
    bool validPhone(const string& phone);
    void checkMoneyValue(double amount);
    void validate(ShiftType shift);
    void validate(StoreArea area);
}
