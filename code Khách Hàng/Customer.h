#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <iostream>
#include <string>
#include "Date.h"

using namespace std;

// LỚP GỐC TRỪU TƯỢNG: Customer - Chứa thông tin và hành vi chung của mọi KH
class Customer {
private:
    string customerId;         // Mã khách hàng (VD: KH01, DT01)
    int currentBorrowed;       // Số món đồ đang mượn hiện tại
    static int totalCustomers; // Đếm tổng số khách hàng đang tồn tại

protected:
    string phone, email, address; // Số điện thoại, email, địa chỉ

public:
    Customer(const string& id, const string& p, const string& mail,
             const string& addr, int borrowed = 0);
    virtual ~Customer(); // Hàm hủy ảo giải phóng đúng lớp con

    static int getTotalCustomers(); // Lấy tổng số khách hàng hiện có

    // Các hàm getter
    string getCustomerId() const;
    int getCurrentBorrowedCount() const;

    // Các hàm setter cập nhật thông tin liên hệ
    void setPhone(const string& p);
    void setEmail(const string& m);
    void setAddress(const string& a);

    // Các phương thức thuần ảo (bắt buộc lớp con cài đặt)
    virtual string getName() const = 0;                            // Tên KH
    virtual double calculateDiscount(const Date& today) const = 0; // Giảm giá
    virtual int getRentalLimit(const Date& today) const = 0;       // Hạn mức

    // Phương thức ảo có hành vi mặc định
    virtual double getFinalDiscount(const Date& today) const; // % giảm giá thực tế hôm nay

    // Nghiệp vụ thuê / trả đồ
    bool canRent(int qty, const Date& today) const;
    bool borrowItems(int qty, const Date& today);
    bool returnItems(int qty);

    virtual void display() const; // In thông tin chung của khách hàng
};

#endif
