#pragma once

#include "Staff.h"

// [OOP] Kế thừa: nhân viên kho dùng dữ liệu chung của Staff và có thêm khu vực kho.
class InventoryClerk : public Staff {
public:
    InventoryClerk(const string& name, const string& phone, const StaffDate& date,
                   double salary, StoreArea area);
    // [OOP] Đa hình: ghi đè hai hàm ảo để hiển thị đúng thông tin nhân viên kho.
    string getRole() const override;
    void display(ostream& os) const override;

private:
    StoreArea area_;
};
