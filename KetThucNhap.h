#pragma once

#include <exception>

using namespace std;

// Báo cho main() khi luồng nhập đã đóng để chương trình thoát bình thường.
class KetThucNhap : public exception {
public:
    const char* what() const noexcept override;
};
