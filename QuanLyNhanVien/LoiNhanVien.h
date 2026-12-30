#pragma once

#include <stdexcept>
#include <string>

using namespace std;

class LoiNhanVien : public runtime_error {
public:
    explicit LoiNhanVien(const string& thongBao);
};
