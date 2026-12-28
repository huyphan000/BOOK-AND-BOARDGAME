#ifndef IRENEWABLE_H
#define IRENEWABLE_H

#include "Date.h"

// INTERFACE THUẦN: IRenewable - Dành cho KH có thẻ / gói ưu đãi cần gia hạn (HSSV, VIP)
class IRenewable {
public:
    virtual ~IRenewable() {}
    virtual bool isExpired(const Date& today) const = 0; // Đã hết hạn chưa
    virtual bool renewExpiry(const Date& newExpiry) = 0; // Gia hạn mới
    virtual Date getExpiryDate() const = 0;              // Lấy ngày hết hạn
};

#endif
