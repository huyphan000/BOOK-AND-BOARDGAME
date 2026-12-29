#pragma once

#include "Staff.h"

// [OOP] Kế thừa: nhân viên bán hàng bổ sung khu vực và chỉ tiêu doanh số.
class SalesAssistant : public Staff {
public:
    SalesAssistant(const string& name, const string& phone, const StaffDate& date,
                   double salary, StoreArea area, double target);
    // [OOP] Đa hình: ghi đè hai hàm ảo để hiển thị đúng thông tin nhân viên bán hàng.
    string getRole() const override;
    void display(ostream& os) const override;

private:
    StoreArea area_;
    double target_;
};
