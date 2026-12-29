#pragma once

#include "StaffDate.h"
#include "StaffException.h"
#include <ostream>
#include <string>

using namespace std;

enum class ShiftType { Morning, Afternoon, Evening };
enum class StoreArea { Comics, Boardgames, General };

string toString(ShiftType shift);
string toString(StoreArea area);

class Staff {
public:
    virtual ~Staff() = default;
    Staff(const Staff&) = delete;
    Staff& operator=(const Staff&) = delete;

    // [OOP] Trừu tượng: getRole() là hàm thuần ảo nên không thể tạo trực tiếp Staff.
    // Mỗi lớp nhân viên cụ thể phải cung cấp cách xác định chức vụ của mình.
    virtual string getRole() const = 0;
    // [OOP] Đa hình: mỗi lớp con có thể ghi đè display() để in thông tin riêng.
    virtual void display(ostream& os) const;

    // [OOP] Đóng gói: getter cho phép đọc, setter kiểm tra dữ liệu trước khi lưu.
    const string& getId() const;
    const string& getName() const;
    const string& getPhone() const;
    const StaffDate& getHireDate() const;
    double getBaseSalary() const;

    void setName(const string& name);
    void setPhone(const string& phone);
    void setBaseSalary(double salary);
    static string formatMoney(double amount);
    friend ostream& operator<<(ostream& os, const Staff& staff);

protected:
    Staff(const string& name, const string& phone, const StaffDate& date, double salary);
    // [OOP] Đóng gói: lớp con được gọi assignId(), còn mã bên ngoài không được gọi trực tiếp.
    void assignId(const string& prefix);

private:
    // [OOP] Đóng gói: private ngăn lớp con và mã bên ngoài sửa trực tiếp dữ liệu chung.
    string staffId_, name_, phone_;
    StaffDate hireDate_;
    double baseSalary_;
};
