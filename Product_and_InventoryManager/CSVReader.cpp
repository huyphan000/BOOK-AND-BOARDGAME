#include "CSVReader.h"
#include <fstream>

using namespace std;

string CSVReader::catKhoangTrang(const string& s) const {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) {
        return "";
    }
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

vector<string> CSVReader::tachDongCSV(string line) const {
    if (line.size() >= 3 &&
        static_cast<unsigned char>(line[0]) == 0xEF &&
        static_cast<unsigned char>(line[1]) == 0xBB &&
        static_cast<unsigned char>(line[2]) == 0xBF) {
        line = line.substr(3);
    }

    vector<string> cot;
    string chuoi = "";
    bool trongNgoac = false;

    for (size_t i = 0; i < line.length(); i++) {
        char c = line[i];
        if (c == '\r') {
            continue;
        }

        if (c == '"') {
            if (trongNgoac && i + 1 < line.length() && line[i + 1] == '"') {
                chuoi += '"';
                i++;
            } else {
                trongNgoac = !trongNgoac;
            }
        } else if (c == ',' && !trongNgoac) {
            cot.push_back(chuoi);
            chuoi = "";
        } else {
            chuoi += c;
        }
    }

    cot.push_back(chuoi);
    return cot;
}

int CSVReader::timCot(const vector<string>& tenCot, const string& ten) const {
    string mucTieu = catKhoangTrang(ten);
    for (size_t i = 0; i < tenCot.size(); i++) {
        if (catKhoangTrang(tenCot[i]) == mucTieu) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

string CSVReader::layGiaTri(const vector<string>& cot,
                            const vector<string>& tenCot,
                            const string& ten) const {
    int viTri = timCot(tenCot, ten);
    if (viTri < 0 || static_cast<size_t>(viTri) >= cot.size()) {
        return "";
    }
    return catKhoangTrang(cot[static_cast<size_t>(viTri)]);
}

int CSVReader::docSo(const string& s, int macDinh) const {
    string clean = catKhoangTrang(s);
    if (clean.empty()) {
        return macDinh;
    }
    try {
        return stoi(clean);
    } catch (...) {
        return macDinh;
    }
}

double CSVReader::docSoThuc(const string& s, double macDinh) const {
    string clean = catKhoangTrang(s);
    if (clean.empty()) {
        return macDinh;
    }
    try {
        return stod(clean);
    } catch (...) {
        return macDinh;
    }
}

bool CSVReader::docToanBoCSV(const string& tenFile,
                             vector<string>& header,
                             vector<vector<string>>& rows) const {
    header.clear();
    rows.clear();

    ifstream file(tenFile);
    if (!file.is_open()) {
        return false;
    }

    string line;
    bool daDocHeader = false;
    while (getline(file, line)) {
        if (catKhoangTrang(line).empty()) {
            continue;
        }
        if (!daDocHeader) {
            header = tachDongCSV(line);
            daDocHeader = true;
        } else {
            rows.push_back(tachDongCSV(line));
        }
    }

    file.close();
    return daDocHeader;
}
