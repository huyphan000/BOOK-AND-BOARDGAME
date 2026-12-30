#include "CSVReader.h"
#include <fstream>

using namespace std;

string CSVReader::catKhoangTrang(const string& chuoi) const {
    size_t batDau = 0;
    while (batDau < chuoi.size() &&
           (chuoi[batDau] == ' ' || chuoi[batDau] == '\t' ||
            chuoi[batDau] == '\r' || chuoi[batDau] == '\n')) {
        ++batDau;
    }
    size_t ketThuc = chuoi.size();
    while (ketThuc > batDau &&
           (chuoi[ketThuc - 1] == ' ' || chuoi[ketThuc - 1] == '\t' ||
            chuoi[ketThuc - 1] == '\r' || chuoi[ketThuc - 1] == '\n')) {
        --ketThuc;
    }
    return chuoi.substr(batDau, ketThuc - batDau);
}

vector<string> CSVReader::tachDongCSV(string dong) const {
    // Loai bo UTF-8 BOM neu co o dau tep
    if (dong.size() >= 3 &&
        static_cast<unsigned char>(dong[0]) == 0xEF &&
        static_cast<unsigned char>(dong[1]) == 0xBB &&
        static_cast<unsigned char>(dong[2]) == 0xBF) {
        dong.erase(0, 3);
    }
    // Loai bo ky tu \r (Windows CRLF)
    if (!dong.empty() && dong.back() == '\r') {
        dong.pop_back();
    }

    vector<string> ketQua;
    string oHienTai;
    bool dangTrongNgoacKep = false;

    for (size_t chiSo = 0; chiSo < dong.size(); ++chiSo) {
        char kyTu = dong[chiSo];
        if (kyTu == '"') {
            if (dangTrongNgoacKep && chiSo + 1 < dong.size() && dong[chiSo + 1] == '"') {
                oHienTai.push_back('"');
                ++chiSo;
            } else {
                dangTrongNgoacKep = !dangTrongNgoacKep;
            }
        } else if (kyTu == ',' && !dangTrongNgoacKep) {
            ketQua.push_back(catKhoangTrang(oHienTai));
            oHienTai.clear();
        } else {
            oHienTai.push_back(kyTu);
        }
    }
    ketQua.push_back(catKhoangTrang(oHienTai));
    return ketQua;
}

int CSVReader::timCot(const vector<string>& tenCot, const string& tenCanTim) const {
    string mucTieu = catKhoangTrang(tenCanTim);
    for (size_t chiSo = 0; chiSo < tenCot.size(); ++chiSo) {
        if (catKhoangTrang(tenCot[chiSo]) == mucTieu) {
            return static_cast<int>(chiSo);
        }
    }
    return -1;
}

string CSVReader::layGiaTri(const vector<string>& cacCot,
                            const vector<string>& tenCot,
                            const string& tenCanTim) const {
    int viTri = timCot(tenCot, tenCanTim);
    if (viTri < 0 || static_cast<size_t>(viTri) >= cacCot.size()) {
        return "";
    }
    return cacCot[static_cast<size_t>(viTri)];
}

int CSVReader::docSo(const string& chuoi, int macDinh) const {
    string daCat = catKhoangTrang(chuoi);
    if (daCat.empty()) return macDinh;
    try {
        return stoi(daCat);
    } catch (...) {
        return macDinh;
    }
}

double CSVReader::docSoThuc(const string& chuoi, double macDinh) const {
    string daCat = catKhoangTrang(chuoi);
    if (daCat.empty()) return macDinh;
    try {
        return stod(daCat);
    } catch (...) {
        return macDinh;
    }
}

bool CSVReader::docToanBoCSV(const string& tenTep,
                             vector<string>& tieuDeCot,
                             vector<vector<string>>& cacDong) const {
    tieuDeCot.clear();
    cacDong.clear();

    ifstream tepDoc(tenTep);
    if (!tepDoc.is_open()) {
        return false;
    }

    string dong;
    while (getline(tepDoc, dong)) {
        if (!catKhoangTrang(dong).empty()) {
            tieuDeCot = tachDongCSV(dong);
            break;
        }
    }
    if (tieuDeCot.empty()) {
        return false;
    }

    while (getline(tepDoc, dong)) {
        if (catKhoangTrang(dong).empty()) continue;
        cacDong.push_back(tachDongCSV(dong));
    }
    return true;
}
