#ifndef DATE_H
#define DATE_H

#include <iostream>
#include <string>

using namespace std;

// LỚP NGÀY THÁNG (Date) - Quản lý ngày/tháng/năm cho ngày sinh và hạn thẻ
class Date {
private:
    int day, month, year; // Ngày, tháng, năm

    static bool isLeap(int y);            // Kiểm tra năm nhuận
    static int daysInMonth(int m, int y); // Số ngày tối đa trong tháng

public:
    static bool isValid(int d, int m, int y); // Kiểm tra ngày hợp lệ
    Date(int d = 1, int m = 1, int y = 2026); // Khởi tạo ngày hợp lệ

    int getMonth() const; // Lấy tháng (chỉ đọc, dùng để xét ưu đãi tháng sinh nhật)

    bool isOnOrAfter(const Date& o) const; // Kiểm tra ngày này >= ngày o
    string toString() const;               // Chuyển thành chuỗi "dd/mm/yyyy"
    void display() const;                  // In ngày tháng ra màn hình
};

#endif
