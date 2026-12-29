#include "StaffException.h"

using namespace std;

StaffException::StaffException(const string& message) : runtime_error(message) {}
