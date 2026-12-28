// ######## [KHANH] PHAN PHU TRACH: Le Gia Khanh (A48572) - Du lieu, rang buoc, chuong trinh chinh ########
#ifndef TKB_DATA_LOADER_H
#define TKB_DATA_LOADER_H

#include "models.h"

#include <string>
#include <vector>

namespace tkb {

// Ket qua doc va chuan hoa bo du lieu bai toan
struct LoadResult {
    bool ok = false;
    ProblemData data;
    std::vector<std::string> errors;
    std::vector<std::string> warnings;
};

// Ket qua doc tep lich CSV (dung cho witness.csv hoac tep lich da xuat)
struct ScheduleFileResult {
    bool ok = false;
    Schedule schedule;
    std::vector<std::string> errors;
    std::vector<std::string> warnings;
};

// Doc bo du lieu tu mot thu muc chua sessions.csv, rooms.csv va busy.csv.
// Luu y: Khong bao gio doc witness.csv lam dau vao cho thuat toan lap lich.
LoadResult loadProblemFromDirectory(const std::string& dir_path);

// Doc bo du lieu tu 3 duong dan tep cu the.
LoadResult loadProblemFromFiles(
    const std::string& sessions_path,
    const std::string& rooms_path,
    const std::string& busy_path,
    const std::string& dataset_name = "");

// Doc tep lich CSV (header: id,day,slot,room) - chi dung de doi chieu witness.csv sau khi chay.
ScheduleFileResult loadScheduleFromCsv(const std::string& csv_path);

// Luu lich ra tep CSV (header: id,day,slot,room).
bool saveScheduleToCsv(
    const std::string& csv_path,
    const Schedule& schedule,
    std::string* error_msg = nullptr);

// Quet thu muc goc de tim cac thu muc con chua du 3 tep sessions.csv, rooms.csv, busy.csv.
std::vector<std::string> discoverDatasetDirectories(const std::string& root_dir);

// Cac ham tien ich xu ly chuoi/CSV (public de unit test co the kiem thu truc tiep)
std::string trimWhitespace(const std::string& s);
std::string stripUtf8Bom(const std::string& s);
std::vector<std::string> splitCsvLine(const std::string& line);
bool parseStrictInt(const std::string& raw, int& out_value);

}  // namespace tkb

#endif  // TKB_DATA_LOADER_H
