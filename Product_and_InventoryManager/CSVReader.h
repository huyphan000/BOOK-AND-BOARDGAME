#ifndef CSV_READER_H
#define CSV_READER_H

#include <string>
#include <vector>

// =====================================================================
// LOP CO SO DOC DU LIEU CSV DUNG CHUNG CHO TOAN NHOM: CSVReader
// =====================================================================
class CSVReader {
protected:
    std::string catKhoangTrang(const std::string& s) const;
    std::vector<std::string> tachDongCSV(std::string line) const;
    int timCot(const std::vector<std::string>& tenCot, const std::string& ten) const;
    std::string layGiaTri(const std::vector<std::string>& cot,
                          const std::vector<std::string>& tenCot,
                          const std::string& ten) const;
    int docSo(const std::string& s, int macDinh = 0) const;
    double docSoThuc(const std::string& s, double macDinh = 0.0) const;
    bool docToanBoCSV(const std::string& tenFile,
                      std::vector<std::string>& header,
                      std::vector<std::vector<std::string>>& rows) const;

public:
    CSVReader() = default;
    virtual ~CSVReader() = default;
};

#endif
