#ifndef STAFF_NO_MAIN

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include "StaffRoster.h"
#include "StaffUtils.h"
#include "InputClosed.h"
#include "Cashier.h"
#include "InventoryClerk.h"
#include "StoreManager.h"
#include "SalesAssistant.h"
#include <cmath>
#include <exception>
#include <iostream>
#include <limits>
#include <sstream>

using namespace std;
using namespace staff_utils;

namespace {
    string readLine(const string& prompt) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) throw InputClosed();
        return trimmed(line);
    }

    template<class T>
    T readNumber(const string& prompt, T minimum, T maximum) {
        for (;;) {
            istringstream parser(readLine(prompt));
            T value{};
            char extra;
            if ((parser >> value) && !(parser >> extra) &&
                isfinite(static_cast<double>(value)) && value >= minimum && value <= maximum)
                return value;
            cout << "Giá trị không hợp lệ. Nhập một số từ " << minimum << " đến " << maximum << ".\n";
        }
    }

    string readName() {
        for (;;) {
            const string name = readLine("Họ và tên: ");
            if (!name.empty() && name.size() <= STAFF_MAX_NAME_BYTES) return name;
            cout << "Họ tên không được trống và không quá 100 byte UTF-8.\n";
        }
    }

    string readPhone() {
        for (;;) {
            const string phone = readLine("Số điện thoại: ");
            if (validPhone(phone)) return phone;
            cout << "Số điện thoại phải có đúng 10 chữ số và bắt đầu bằng 0.\n";
        }
    }

    StaffDate readHireDate() {
        for (;;) {
            istringstream parser(readLine("Ngày vào làm (dd/mm/yyyy): "));
            int day, month, year;
            char firstSlash, secondSlash, extra;
            if (!(parser >> day >> firstSlash >> month >> secondSlash >> year) ||
                firstSlash != '/' || secondSlash != '/' || (parser >> extra)) {
                cout << "Nhập ngày theo dạng dd/mm/yyyy, ví dụ 15/03/2024.\n";
                continue;
            }
            try {
                const StaffDate date(day, month, year);
                if (StaffDate::today() < date) throw StaffException("Ngày vào làm không được ở tương lai");
                return date;
            }
            catch (const StaffException& error) {
                cout << error.what() << ". Nhập lại.\n";
            }
        }
    }

    double readMoney(const string& prompt, double minimum) {
        const double maximum = nextafter(static_cast<double>((numeric_limits<long long>::max)()), 0.0);
        return readNumber<double>(prompt, minimum, maximum);
    }

    double readBaseSalary() {
        return readMoney("Lương cơ bản (VND, ví dụ 7000000): ", 0.0);
    }

    StoreArea readArea() {
        cout << "Khu vực: 1. Truyện tranh | 2. Boardgame | 3. Tổng hợp\n";
        return static_cast<StoreArea>(readNumber<int>("Chọn khu vực: ", 1, 3) - 1);
    }

    Staff* readExistingStaff(StaffRoster& roster) {
        const string id = readLine("Mã nhân viên: ");
        Staff* staff = roster.findById(id);
        if (!staff) cout << "Không tìm thấy nhân viên có mã " << id << ".\n";
        return staff;
    }

    void inputStaff(StaffRoster& roster) {
        cout << "\n--- THÊM NHÂN VIÊN ---\n"
             << "1. Thu ngân (Cashier)\n2. Nhân viên kho (InventoryClerk)\n"
             << "3. Quản lý cửa hàng (StoreManager)\n4. Nhân viên bán hàng (SalesAssistant)\n0. Hủy\n";
        const int role = readNumber<int>("Chọn chức vụ: ", 0, 4);
        if (role == 0) return;

        const string name = readName();
        const string phone = readPhone();
        const StaffDate hireDate = readHireDate();
        const double salary = readBaseSalary();
        Staff* created = nullptr;
        switch (role) {
        case 1: {
            const int counter = readNumber<int>("Quầy làm việc (1-10): ", 1, CASHIER_MAX_COUNTER);
            cout << "Ca làm: 1. Sáng (7h-12h) | 2. Chiều (12h-17h) | 3. Tối (17h-22h)\n";
            const auto shift = static_cast<ShiftType>(readNumber<int>("Chọn ca: ", 1, 3) - 1);
            created = roster.hire<Cashier>(name, phone, hireDate, salary, counter, shift);
            break;
        }
        case 2:
            created = roster.hire<InventoryClerk>(name, phone, hireDate, salary, readArea());
            break;
        case 3:
            created = roster.hire<StoreManager>(name, phone, hireDate, salary);
            break;
        case 4: {
            const StoreArea area = readArea();
            const double target = readMoney("Chỉ tiêu doanh số tháng (VND, tối thiểu 1000000): ",
                                            SALES_MIN_TARGET);
            created = roster.hire<SalesAssistant>(name, phone, hireDate, salary, area, target);
            break;
        }
        default: return;
        }
        cout << "Đã thêm nhân viên: " << created->getId() << " | " << created->getName()
             << " | " << created->getRole() << '\n';
    }

    void searchStaff(StaffRoster& roster) {
        cout << "\nTìm theo: 1. Mã nhân viên | 2. Họ tên | 3. Chức vụ\n";
        const int choice = readNumber<int>("Chọn cách tìm: ", 1, 3);
        if (choice == 1) {
            if (const Staff* staff = readExistingStaff(roster)) cout << *staff;
            return;
        }
        const string keyword = readLine("Từ khóa: ");
        if (keyword.empty()) {
            cout << "Từ khóa không được để trống.\n";
            return;
        }
        const auto matches = choice == 2 ? roster.findByName(keyword) : roster.findByRole(keyword);
        cout << "Tìm thấy " << matches.size() << " nhân viên.\n";
        for (const Staff* staff : matches) cout << *staff << '\n';
    }

    void editStaff(StaffRoster& roster) {
        Staff* staff = readExistingStaff(roster);
        if (!staff) return;
        cout << "Đang sửa: " << staff->getName() << '\n'
             << "1. Họ tên | 2. Số điện thoại | 3. Lương cơ bản | 0. Hủy\n";
        switch (readNumber<int>("Chọn thông tin cần sửa: ", 0, 3)) {
        case 0: return;
        case 1: staff->setName(readName()); break;
        case 2: staff->setPhone(readPhone()); break;
        case 3: staff->setBaseSalary(readBaseSalary()); break;
        }
        cout << "Đã cập nhật nhân viên " << staff->getId() << ".\n";
    }

    void deleteStaff(StaffRoster& roster) {
        const Staff* staff = readExistingStaff(roster);
        if (!staff) return;
        const string id = staff->getId();
        cout << "Xóa " << id << " | " << staff->getName() << " khỏi danh sách?\n";
        if (readNumber<int>("1. Xác nhận xóa | 0. Hủy: ", 0, 1) == 0) return;
        if (roster.remove(id)) cout << "Đã xóa nhân viên " << id << ".\n";
    }

    int runStaffMenu() {
        StaffRoster roster;
        cout << "QUẢN LÝ NHÂN VIÊN CỬA HÀNG TRUYỆN TRANH VÀ BOARDGAME\n"
             << "Danh sách ban đầu trống. Dữ liệu chỉ lưu trong lần chạy hiện tại.\n";
        for (;;) {
            cout << "\n========== MENU NHÂN VIÊN (" << roster.size() << " người) ==========\n"
                 << "1. Thêm nhân viên\n2. Xem danh sách nhân viên\n3. Tìm kiếm nhân viên\n"
                 << "4. Sửa thông tin nhân viên\n5. Xóa nhân viên\n0. Thoát\n";
            try {
                switch (readNumber<int>("Lựa chọn: ", 0, 5)) {
                case 0: cout << "Đã thoát chương trình.\n"; return 0;
                case 1: inputStaff(roster); break;
                case 2: roster.displayAll(); break;
                case 3: searchStaff(roster); break;
                case 4: editStaff(roster); break;
                case 5: deleteStaff(roster); break;
                }
            }
            catch (const StaffException& error) {
                cout << "Không thực hiện được: " << error.what() << ".\n";
            }
        }
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    try {
        return runStaffMenu();
    }
    catch (const InputClosed& error) {
        cout << '\n' << error.what() << '\n';
        return 0;
    }
    catch (const exception& error) {
        cerr << "Không thể tiếp tục: " << error.what() << '\n';
        return 1;
    }
}
#endif // STAFF_NO_MAIN
