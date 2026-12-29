#pragma once

#include <string>

using namespace std;

class StaffDate {
public:
    StaffDate(int day, int month, int year);
    static StaffDate today();
    int getDay() const;
    int getMonth() const;
    int getYear() const;
    string format() const;
    bool operator<(const StaffDate& other) const;
    bool operator==(const StaffDate& other) const;

private:
    static bool isLeap(int year);
    static int daysInMonth(int month, int year);
    int day_, month_, year_;
};
