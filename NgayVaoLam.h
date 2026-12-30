#pragma once

#include <string>

using namespace std;

class NgayVaoLam {
public:
    NgayVaoLam(int ngay, int thang, int nam);
    static NgayVaoLam homNay();
    int layNgay() const;
    int layThang() const;
    int layNam() const;
    string dinhDang() const;
    bool operator<(const NgayVaoLam& ngayKhac) const;
    bool operator==(const NgayVaoLam& ngayKhac) const;

private:
    static bool laNamNhuan(int nam);
    static int soNgayTrongThang(int thang, int nam);
    int ngay_, thang_, nam_;
};
