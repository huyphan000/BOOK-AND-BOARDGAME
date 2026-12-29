#pragma once

#include "Staff.h"

// [OOP] Kế thừa: quản lý dùng lại các thuộc tính của Staff và có cách hiển thị riêng.
class StoreManager : public Staff {
public:
    StoreManager(const string& name, const string& phone, const StaffDate& date, double salary);
    // [OOP] Đa hình: ghi đè hai hàm ảo để hiển thị đúng thông tin quản lý cửa hàng.
    string getRole() const override;
    void display(ostream& os) const override;
};
