#pragma once

#include "Staff.h"

// [OOP] Kế thừa: thu ngân là một nhân viên, có thêm số quầy và ca làm.
class Cashier : public Staff {
public:
    Cashier(const string& name, const string& phone, const StaffDate& date,
            double salary, int counter, ShiftType shift);
    // [OOP] Đa hình: override giúp kiểm tra hai hàm này ghi đè đúng hàm ảo của Staff.
    string getRole() const override;
    void display(ostream& os) const override;

private:
    int counter_;
    ShiftType shift_;
};
