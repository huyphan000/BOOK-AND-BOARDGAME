#include "StaffRoster.h"

using namespace std;

namespace {
    string lowerAscii(string text) {
        for (char& c : text) {
            if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
        }
        return text;
    }
}

size_t StaffRoster::size() const { return staff_.size(); }

Staff* StaffRoster::findById(const string& id) const {
    for (const auto& staff : staff_) {
        if (staff->getId() == id) return staff.get();
    }
    return nullptr;
}

vector<Staff*> StaffRoster::findByName(const string& keyword) const {
    return search(keyword, false);
}

vector<Staff*> StaffRoster::findByRole(const string& keyword) const {
    return search(keyword, true);
}

vector<Staff*> StaffRoster::search(const string& keyword, bool byRole) const {
    const string key = lowerAscii(keyword);
    vector<Staff*> result;
    for (const auto& staff : staff_) {
        const string text = byRole ? staff->getRole() : staff->getName();
        if (lowerAscii(text).find(key) != string::npos) result.push_back(staff.get());
    }
    return result;
}

bool StaffRoster::remove(const string& id) {
    for (auto it = staff_.begin(); it != staff_.end(); ++it) {
        if ((*it)->getId() == id) {
            staff_.erase(it);
            return true;
        }
    }
    return false;
}

void StaffRoster::displayAll(ostream& os) const {
    if (staff_.empty()) os << "(Danh sách nhân viên trống)\n";
    // [OOP] Đa hình: toán tử << gọi display() theo loại nhân viên thực tế.
    for (const auto& staff : staff_) os << *staff << '\n';
}
