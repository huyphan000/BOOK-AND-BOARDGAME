#ifndef CSV_READER_H
#define CSV_READER_H

#include <string>
#include <vector>

// =====================================================================
// LOP CO SO DOC DU LIEU CSV DUNG CHUNG CHO TOAN NHOM: CSVReader
// =====================================================================
class CSVReader {
protected:
    std::string catKhoangTrang(const std::string& chuoi) const;
    std::vector<std::string> tachDongCSV(std::string dong) const;
    int timCot(const std::vector<std::string>& tenCot, const std::string& tenCanTim) const;
    std::string layGiaTri(const std::vector<std::string>& cacCot,
                          const std::vector<std::string>& tenCot,
                          const std::string& tenCanTim) const;
    int docSo(const std::string& chuoi, int macDinh = 0) const;
    double docSoThuc(const std::string& chuoi, double macDinh = 0.0) const;
    bool docToanBoCSV(const std::string& tenTep,
                      std::vector<std::string>& tieuDeCot,
                      std::vector<std::vector<std::string>>& cacDong) const;

public:
    CSVReader() = default;
    virtual ~CSVReader() = default;
};

#endif
