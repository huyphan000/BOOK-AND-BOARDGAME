#include <iostream>
#include <string>
#include <sstream>
#ifdef _WIN32
#include <windows.h>
#endif
#include "NgayThang.h"
#include "IGiaHan.h"
#include "KhachHang.h"
#include "KhachThuong.h"
#include "KhachHSSV.h"
#include "KhachVIP.h"
#include "DoiTacCafe.h"
#include "KhachCLB.h"
#include "DoiTacSuKien.h"

using namespace std;

const int SO_KH_TOI_DA = 100; // Số lượng khách hàng tối đa trong mảng

// chuyenChuThuong: Chuyển chuỗi về chữ thường để tìm kiếm không phân biệt hoa/thường
string chuyenChuThuong(string s) {
    for (int i = 0; i < (int)s.length(); i++)
        if (s[i] >= 'A' && s[i] <= 'Z') s[i] += ('a' - 'A');
    return s;
}

// nhapSoNguyen: Nhập số nguyên an toàn, tránh lặp vô hạn khi người dùng gõ chữ
int nhapSoNguyen(const string& nhan) {
    int giaTri = 0;
    while (true) {
        cout << nhan;
        if (cin >> giaTri) {
            cin.ignore(1000, '\n');
            return giaTri;
        }
        if (cin.eof()) return 0;
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Vui lòng nhập số hợp lệ!\n";
    }
}

// nhapNgay: Hỗ trợ nhập "dd/mm/yyyy", "dd-mm-yyyy" hoặc "dd mm yyyy"
NgayThang nhapNgay(const string& nhan) {
    while (true) {
        cout << nhan << " (dd/mm/yyyy): ";
        string chuoi;
        if (!getline(cin, chuoi)) return NgayThang();
        for (int i = 0; i < (int)chuoi.length(); i++) {
            if (chuoi[i] == '/' || chuoi[i] == '-') chuoi[i] = ' ';
        }
        stringstream ss(chuoi);
        int d, m, y;
        char du;
        if (ss >> d >> m >> y && !(ss >> du)
            && NgayThang::hopLe(d, m, y)) {
            return NgayThang(d, m, y);
        }
        cout << "Ngày không hợp lệ! Vui lòng nhập lại (VD: 12/12/2027).\n";
    }
}

// timViTriTheoMa: Tìm vị trí (index) khách hàng theo mã KH, không thấy trả -1
int timViTriTheoMa(KhachHang* ds[], int n, const string& ma) {
    for (int i = 0; i < n; i++)
        if (ds[i]->layMaKH() == ma) return i;
    return -1;
}

// timTheoMa: Tìm con trỏ khách hàng theo mã KH trong mảng ds[]
KhachHang* timTheoMa(KhachHang* ds[], int n, const string& ma) {
    int vt = timViTriTheoMa(ds, n, ma);
    if (vt != -1) return ds[vt];
    else return NULL;
}

// inThongTin: In chi tiết thông tin, hạn mức và % giảm giá hôm nay của 1 KH
void inThongTin(const KhachHang* kh, const NgayThang& homNay) {
    kh->hienThi();
    int giamMacDinh = (int)(kh->tinhGiamGia(homNay) * 100 + 0.5);
    int giamHomNay  = (int)(kh->tinhGiamThucTe(homNay) * 100 + 0.5);
    cout << "Hạn mức: " << kh->layHanMucMuon(homNay) << " món"
         << " | Giảm mặc định: " << giamMacDinh << "%"
         << " | Giảm hôm nay: " << giamHomNay << "%";
    const IGiaHan* gh = dynamic_cast<const IGiaHan*>(kh);
    if (gh != NULL && gh->daHetHan(homNay))
        cout << " [HẾT HẠN THẺ/VIP]";
    cout << "\n";
}

// nhapKhachHang: Nhập thông tin theo thứ tự tự nhiên và tạo đúng loại KH (1-6)
KhachHang* nhapKhachHang(KhachHang* ds[], int n, const NgayThang& homNay) {
    cout << "\n1.Khách thường  2.HSSV  3.VIP  4.Quán Cafe  5.CLB  6.Sự kiện\n";
    int loai = nhapSoNguyen("Chọn loại (1-6): ");
    if (loai < 1 || loai > 6) loai = 1;

    // 1. Nhập Mã KH và kiểm tra rỗng / trùng lặp
    string ma;
    do {
        cout << "Mã KH: "; getline(cin, ma);
        if (ma.empty()) cout << "Mã KH không được để trống!\n";
        else if (timTheoMa(ds, n, ma) != NULL) cout << "Mã đã tồn tại!\n";
    } while (ma.empty() || timTheoMa(ds, n, ma) != NULL);

    // 2. Nhập tên và thông tin định danh trước
    string hoTen, gioiTinh, tenToChuc;
    NgayThang ngaySinh;
    if (loai <= 3) {
        cout << "Họ tên: "; getline(cin, hoTen);
        ngaySinh = nhapNgay("Ngày sinh");
        cout << "Giới tính: "; getline(cin, gioiTinh);
    } else {
        cout << "Tên tổ chức: "; getline(cin, tenToChuc);
    }

    // 3. Nhập thông tin liên hệ chung
    string soDT, email, diaChi;
    cout << "SĐT: "; getline(cin, soDT);
    cout << "Email: "; getline(cin, email);
    cout << "Địa chỉ: "; getline(cin, diaChi);

    // 4. Nhập thông tin riêng từng phân khúc và khởi tạo đối tượng
    KhachHang* khMoi = NULL;
    if (loai == 1) {
        khMoi = new KhachThuong(ma, soDT, email, hoTen, ngaySinh, gioiTinh, diaChi, 0);
    } else if (loai == 2) {
        string mssv, truong;
        cout << "MSSV: "; getline(cin, mssv);
        cout << "Trường: "; getline(cin, truong);
        khMoi = new KhachHSSV(ma, soDT, email, hoTen, ngaySinh, gioiTinh, diaChi, mssv, truong, nhapNgay("Hạn thẻ"), 0);
    } else if (loai == 3) {
        NgayThang han = nhapNgay("Hạn VIP");
        double phi = nhapSoNguyen("Phí VIP: ");
        khMoi = new KhachVIP(ma, soDT, email, hoTen, ngaySinh, gioiTinh, diaChi, han, phi, 0);
    } else if (loai == 4) {
        int thangHD = nhapSoNguyen("Số tháng hợp đồng: ");
        khMoi = new DoiTacCafe(ma, soDT, email, tenToChuc, diaChi, thangHD, 0);
    } else if (loai == 5) {
        string loaiCLB;
        cout << "Loại CLB: "; getline(cin, loaiCLB);
        int soTV = nhapSoNguyen("Số thành viên: ");
        khMoi = new KhachCLB(ma, soDT, email, tenToChuc, diaChi, loaiCLB, soTV, 0);
    } else {
        string tenSK;
        cout << "Tên sự kiện: "; getline(cin, tenSK);
        int soNgay = nhapSoNguyen("Số ngày: ");
        khMoi = new DoiTacSuKien(ma, soDT, email, tenToChuc, diaChi, tenSK, soNgay, 0);
    }

    // 5. Nhập số món đang mượn sau cùng và kiểm tra hạn mức
    int dangMuon = nhapSoNguyen("Đang mượn (0 nếu là khách mới, tối đa " + to_string(khMoi->layHanMucMuon(homNay)) + " món): ");
    if (dangMuon > 0) {
        if (!khMoi->muonDo(dangMuon, homNay)) {
            cout << "Số món mượn ban đầu vượt hạn mức (" << khMoi->layHanMucMuon(homNay)
                 << " món) -> Đặt mặc định là 0 món!\n";
        }
    }
    return khMoi;
}

// suaKhachHang: Sửa SĐT, email, địa chỉ hoặc gia hạn thẻ HSSV / gói VIP
void suaKhachHang(KhachHang* ds[], int n, const NgayThang& homNay) {
    string ma;
    cout << "Nhập mã KH cần sửa: "; getline(cin, ma);
    KhachHang* kh = timTheoMa(ds, n, ma);
    if (kh == NULL) { cout << "Không tìm thấy khách hàng!\n"; return; }

    inThongTin(kh, homNay);
    cout << "1. Sửa SĐT   2. Sửa Email   3. Sửa Địa chỉ   4. Gia hạn thẻ HSSV / VIP\n";
    int luaChon = nhapSoNguyen("Chọn: ");

    string giaTriMoi;
    if (luaChon == 1) {
        cout << "SĐT mới: "; getline(cin, giaTriMoi);
        if (!giaTriMoi.empty()) { kh->datSoDT(giaTriMoi); cout << "Đã cập nhật SĐT!\n"; }
        else cout << "SĐT trống, không thay đổi!\n";
    } else if (luaChon == 2) {
        cout << "Email mới: "; getline(cin, giaTriMoi);
        if (!giaTriMoi.empty()) { kh->datEmail(giaTriMoi); cout << "Đã cập nhật Email!\n"; }
        else cout << "Email trống, không thay đổi!\n";
    } else if (luaChon == 3) {
        cout << "Địa chỉ mới: "; getline(cin, giaTriMoi);
        if (!giaTriMoi.empty()) { kh->datDiaChi(giaTriMoi); cout << "Đã cập nhật Địa chỉ!\n"; }
        else cout << "Địa chỉ trống, không thay đổi!\n";
    } else if (luaChon == 4) {
        IGiaHan* gh = dynamic_cast<IGiaHan*>(kh);
        if (gh == NULL) {
            cout << "Loại khách hàng này không có thẻ / "
                 << "gói VIP để gia hạn!\n";
            return;
        }
        cout << "Hạn hiện tại: " << gh->layNgayHetHan().sangChuoi() << "\n";
        NgayThang hanMoi = nhapNgay("Nhập ngày hết hạn mới");
        if (gh->giaHan(hanMoi)) cout << "Gia hạn thành công!\n";
        else cout << "Ngày gia hạn mới phải sau hạn hiện tại!\n";
    } else {
        cout << "Lựa chọn không hợp lệ!\n";
    }
}

// xoaKhachHang: Xóa khách hàng (chặn xóa nếu khách vẫn đang mượn đồ)
void xoaKhachHang(KhachHang* ds[], int& n) {
    string ma;
    cout << "Nhập mã KH cần xóa: "; getline(cin, ma);
    int vt = timViTriTheoMa(ds, n, ma);
    if (vt == -1) { cout << "Không tìm thấy khách hàng!\n"; return; }

    // Ràng buộc nghiệp vụ: Phải trả hết đồ mới được xóa khách hàng
    if (ds[vt]->laySoMonDangMuon() > 0) {
        cout << "Không thể xóa! Khách này vẫn đang mượn "
             << ds[vt]->laySoMonDangMuon() << " món đồ chưa trả.\n";
        return;
    }

    // Gọi delete -> tự động chạy virtual ~KhachHang() và giảm tongSoKH--
    delete ds[vt];
    for (int i = vt; i < n - 1; i++) {
        ds[i] = ds[i + 1];
    }
    n--;
    cout << "Đã xóa khách hàng " << ma << "!\n";
}

// locKhachHang: Lọc danh sách khách đang mượn đồ hoặc khách hết hạn thẻ/VIP
void locKhachHang(KhachHang* ds[], int n, const NgayThang& homNay) {
    cout << "1. Khách đang mượn đồ (> 0 món)   2. Khách hết hạn thẻ HSSV / VIP\n";
    int luaChon = nhapSoNguyen("Chọn: ");

    int dem = 0;
    for (int i = 0; i < n; i++) {
        const IGiaHan* gh = dynamic_cast<const IGiaHan*>(ds[i]);
        if (luaChon == 1 && ds[i]->laySoMonDangMuon() > 0) {
            inThongTin(ds[i], homNay);
            dem++;
        } else if (luaChon == 2 && gh != NULL && gh->daHetHan(homNay)) {
            inThongTin(ds[i], homNay);
            dem++;
        }
    }
    if (dem == 0) cout << "Không có khách hàng nào phù hợp điều kiện lọc!\n";
}

// napMau: Nạp nhanh 6 khách hàng mẫu (đủ 6 loại) để test
void napMau(KhachHang* ds[], int& n) {
    int daThem = 0;
    if (n < SO_KH_TOI_DA && !timTheoMa(ds, n, "KH01")) { ds[n++] = new KhachThuong("KH01", "0901111111", "an@gmail.com", "Nguyễn Văn An", NgayThang(15, 12, 2003), "Nam", "Quận 1, TP.HCM", 1); daThem++; }
    if (n < SO_KH_TOI_DA && !timTheoMa(ds, n, "KH02")) { ds[n++] = new KhachHSSV("KH02", "0902222222", "binh@hcmus.edu.vn", "Trần Thị Bình", NgayThang(20, 12, 2005), "Nữ", "Thủ Đức, TP.HCM", "24130203", "ĐH KHTN", NgayThang(31, 12, 2027), 2); daThem++; }
    if (n < SO_KH_TOI_DA && !timTheoMa(ds, n, "KH03")) { ds[n++] = new KhachVIP("KH03", "0903333333", "cuong@gmail.com", "Lê Hoàng Cường", NgayThang(10, 5, 1998), "Nam", "Quận 3, TP.HCM", NgayThang(30, 6, 2027), 120000, 4); daThem++; }
    if (n < SO_KH_TOI_DA && !timTheoMa(ds, n, "DT01")) { ds[n++] = new DoiTacCafe("DT01", "0904444444", "contact@boardcafe.vn", "BoardGame Coffee", "Quận 10, TP.HCM", 12, 25); daThem++; }
    if (n < SO_KH_TOI_DA && !timTheoMa(ds, n, "DT02")) { ds[n++] = new KhachCLB("DT02", "0905555555", "clb@hcmus.edu.vn", "CLB BoardGame KHTN", "Quận 5, TP.HCM", "Trường học", 55, 10); daThem++; }
    if (n < SO_KH_TOI_DA && !timTheoMa(ds, n, "DT03")) { ds[n++] = new DoiTacSuKien("DT03", "0906666666", "event@fpt.vn", "FPT Teambuilding", "Quận 7, TP.HCM", "Summer Camp", 3, 18); daThem++; }
    cout << "Đã nạp thêm " << daThem << " khách hàng mẫu!\n";
}

// main: Hàm chính chạy menu quản lý khách hàng
int main() {
    // Bật hỗ trợ nhập / xuất tiếng Việt UTF-8 trên console Windows
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    NgayThang homNay(6, 12, 2026);
    KhachHang* ds[SO_KH_TOI_DA]; // Mảng con trỏ lưu đa hình các loại KH
    int n = 0, chon = -1;

    do {
        cout << "\n===== QUẢN LÝ KHÁCH HÀNG (" << homNay.sangChuoi() << " | Tổng: " << KhachHang::layTongSoKH() << ") =====\n";
        cout << "1. Thêm KH      2. Nạp mẫu       3. Xem DS        4. Tìm theo tên\n";
        cout << "5. Sửa/Gia hạn  6. Xóa KH        7. Thuê đồ       8. Trả đồ\n";
        cout << "9. Lọc KH       10. Đổi ngày     0. Thoát\nChọn: ";

        // Tránh lặp vô hạn nếu người dùng nhập chữ thay vì số
        if (!(cin >> chon)) {
            if (cin.eof()) break;
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Vui lòng nhập số từ 0 đến 10!\n";
            chon = -1;
            continue;
        }
        cin.ignore();

        if (chon == 1) {
            if (n >= SO_KH_TOI_DA) {
                cout << "Danh sách đã đầy (tối đa " << SO_KH_TOI_DA << " khách hàng)!\n";
            } else {
                ds[n] = nhapKhachHang(ds, n, homNay);
                n++;
                cout << "Đã thêm khách hàng thành công!\n";
            }
        } else if (chon == 2) {
            napMau(ds, n);
        } else if (chon == 3) {
            if (n == 0) cout << "Danh sách khách hàng đang trống!\n";
            else for (int i = 0; i < n; i++) inThongTin(ds[i], homNay);
        } else if (chon == 4) {
            string tuKhoa;
            cout << "Nhập tên cần tìm: "; getline(cin, tuKhoa);
            int dem = 0;
            for (int i = 0; i < n; i++) {
                if (chuyenChuThuong(ds[i]->layTen()).find(chuyenChuThuong(tuKhoa)) != string::npos) {
                    inThongTin(ds[i], homNay);
                    dem++;
                }
            }
            if (dem == 0) cout << "Không tìm thấy!\n";
        } else if (chon == 5) {
            suaKhachHang(ds, n, homNay);
        } else if (chon == 6) {
            xoaKhachHang(ds, n);
        } else if (chon == 7 || chon == 8) {
            string ma;
            cout << "Mã KH: "; getline(cin, ma);
            KhachHang* kh = timTheoMa(ds, n, ma);
            if (!kh) { cout << "Không tìm thấy!\n"; continue; }
            int soLuong = nhapSoNguyen("Số lượng: ");
            bool thanhCong = false;
            if (chon == 7) thanhCong = kh->muonDo(soLuong, homNay);
            else thanhCong = kh->traDo(soLuong);
            if (thanhCong) cout << "Cập nhật số lượng mượn thành công!\n";
            else cout << "Thất bại (số lượng không hợp lệ / vượt hạn mức)!\n";
        } else if (chon == 9) {
            locKhachHang(ds, n, homNay);
        } else if (chon == 10) {
            homNay = nhapNgay("Ngày mới");
            cout << "Đã đổi ngày hiện tại sang " << homNay.sangChuoi() << "!\n";
        }
    } while (chon != 0);

    // Giải phóng bộ nhớ động trước khi thoát chương trình
    for (int i = 0; i < n; i++) delete ds[i];
    return 0;
}
