#pragma once

#include "Staff.h"
#include <cstddef>
#include <iostream>
#include <memory>
#include <type_traits>
#include <utility>
#include <vector>

using namespace std;

class StaffRoster {
public:
    // Hàm mẫu cần có phần định nghĩa ở đây để các file khác có thể gọi hire<T>().
    template<class T, class... Args>
    T* hire(Args&&... args) {
        static_assert(is_base_of<Staff, T>::value && !is_abstract<T>::value,
                      "T phải là lớp nhân viên cụ thể kế thừa Staff");
        auto employee = make_unique<T>(forward<Args>(args)...);
        T* result = employee.get();
        staff_.push_back(move(employee));
        return result;
    }

    size_t size() const;
    // Các con trỏ trả về chỉ dùng khi nhân viên vẫn còn trong danh sách.
    Staff* findById(const string& id) const;
    vector<Staff*> findByName(const string& keyword) const;
    vector<Staff*> findByRole(const string& keyword) const;
    bool remove(const string& id);
    void displayAll(ostream& os = cout) const;

private:
    // [OOP] Đa hình: con trỏ kiểu Staff cho phép lưu cả bốn loại nhân viên cùng nhau.
    vector<unique_ptr<Staff>> staff_;
    // [OOP] Trừu tượng: người gọi chọn tìm theo tên hoặc chức vụ, lớp tự duyệt danh sách.
    vector<Staff*> search(const string& keyword, bool byRole) const;
};
