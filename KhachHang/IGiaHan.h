#ifndef I_GIA_HAN_H
#define I_GIA_HAN_H

#include "NgayThang.h"

// INTERFACE THUẦN: IGiaHan - Dành cho KH có thẻ / gói ưu đãi cần gia hạn (HSSV, VIP)
class IGiaHan {
public:
    virtual ~IGiaHan() {}
    virtual bool daHetHan(const NgayThang& homNay) const = 0; // Đã hết hạn chưa
    virtual bool giaHan(const NgayThang& hanMoi) = 0;         // Gia hạn mới
    virtual NgayThang layNgayHetHan() const = 0;              // Lấy ngày hết hạn
};

#endif
