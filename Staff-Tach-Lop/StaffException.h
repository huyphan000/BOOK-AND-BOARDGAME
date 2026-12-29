#pragma once

#include <stdexcept>
#include <string>

using namespace std;

class StaffException : public runtime_error {
public:
    explicit StaffException(const string& message);
};
