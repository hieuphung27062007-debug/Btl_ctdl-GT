// ######## [KHANH] PHAN PHU TRACH: Le Gia Khanh (A48572) - Du lieu, rang buoc, chuong trinh chinh ########
#include "data_loader.h"

#include <algorithm>
#include <cctype>
#include <climits>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <set>
#include <sstream>
#include <tuple>
#include <unordered_set>

namespace fs = std::filesystem;

namespace tkb {

namespace {

std::string toLowerAscii(std::string s) {
    for (char& ch : s) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return s;
}

bool matchHeader(
    const std::vector<std::string>& cols,
    const std::vector<std::string>& expected) {
    if (cols.size() != expected.size()) {
        return false;
    }
    for (std::size_t i = 0; i < expected.size(); ++i) {
        if (toLowerAscii(trimWhitespace(cols[i])) != expected[i]) {
            return false;
        }
    }
    return true;
}

bool readNonEmptyLines(
    const std::string& file_path,
    std::vector<std::pair<int, std::string>>& out_lines,
    std::string& error_msg) {
    std::ifstream in(file_path);
    if (!in.is_open()) {
        error_msg = "Khong the mo tep: " + file_path;
        return false;
    }

    std::string line;
    int line_no = 0;
    while (std::getline(in, line)) {
        ++line_no;
        if (line_no == 1) {
            line = stripUtf8Bom(line);
        }
        // Loai bo '\r' cuoi dong neu tep dung CRLF (Windows)
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (trimWhitespace(line).empty()) {
            continue;
        }
        out_lines.emplace_back(line_no, line);
    }
    return true;
}

}  // namespace

std::string trimWhitespace(const std::string& s) {
    std::size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
        ++start;
    }
    std::size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) {
        --end;
    }
    return s.substr(start, end - start);
}

std::string stripUtf8Bom(const std::string& s) {
    if (s.size() >= 3 &&
        static_cast<unsigned char>(s[0]) == 0xEF &&
        static_cast<unsigned char>(s[1]) == 0xBB &&
        static_cast<unsigned char>(s[2]) == 0xBF) {
        return s.substr(3);
    }
    return s;
}

std::vector<std::string> splitCsvLine(const std::string& line) {
    std::vector<std::string> fields;
    std::string current;
    bool in_quotes = false;

    for (std::size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (in_quotes) {
            if (ch == '"') {
                if (i + 1 < line.size() && line[i + 1] == '"') {
                    current.push_back('"');
                    ++i;
                } else {
                    in_quotes = false;
                }
            } else {
                current.push_back(ch);
            }
        } else {
            if (ch == '"') {
                in_quotes = true;
            } else if (ch == ',') {
                fields.push_back(trimWhitespace(current));
                current.clear();
            } else {
                current.push_back(ch);
            }
        }
    }
    fields.push_back(trimWhitespace(current));
    return fields;
}

bool parseStrictInt(const std::string& raw, int& out_value) {
    std::string s = trimWhitespace(stripUtf8Bom(raw));
    if (s.empty()) {
        return false;
    }
    std::size_t pos = 0;
    if (s[0] == '+' || s[0] == '-') {
        if (s.size() == 1) {
            return false;
        }
        pos = 1;
    }
    for (std::size_t i = pos; i < s.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(s[i]))) {
            return false;
        }
    }
    try {
        long long val = std::stoll(s);
        if (val < INT_MIN || val > INT_MAX) {
            return false;
        }
        out_value = static_cast<int>(val);
        return true;
    } catch (...) {
        return false;
    }
}

LoadResult loadProblemFromDirectory(const std::string& dir_path) {
    fs::path dir(dir_path);
    std::string name = dir.filename().string();
    if (name.empty() && dir.has_parent_path()) {
        name = dir.parent_path().filename().string();
    }

    LoadResult result = loadProblemFromFiles(
        (dir / "sessions.csv").string(),
        (dir / "rooms.csv").string(),
        (dir / "busy.csv").string(),
        name);
    result.data.dataset_dir = dir_path;
    return result;
}

LoadResult loadProblemFromFiles(
    const std::string& sessions_path,
    const std::string& rooms_path,
    const std::string& busy_path,
    const std::string& dataset_name) {
    LoadResult res;
    res.data.dataset_name = dataset_name;

    // ------------------------------------------------------------------------
    // 1. Doc va chuan hoa rooms.csv (room,capacity)
    // ------------------------------------------------------------------------
    {
        std::vector<std::pair<int, std::string>> lines;
        std::string err;
        if (!readNonEmptyLines(rooms_path, lines, err)) {
            res.errors.push_back("[rooms.csv] " + err);
        } else if (lines.empty()) {
            res.errors.push_back("[rooms.csv] Tep rong, thieu dong tieu de 'room,capacity'.");
        } else {
            auto header = splitCsvLine(lines[0].second);
            if (!matchHeader(header, {"room", "capacity"})) {
                res.errors.push_back(
                    "[rooms.csv] Dong " + std::to_string(lines[0].first) +
                    ": Tieu de khong hop le (yeu cau: room,capacity).");
            } else {
                std::unordered_set<std::string> seen_rooms;
                for (std::size_t i = 1; i < lines.size(); ++i) {
                    int line_no = lines[i].first;
                    auto cols = splitCsvLine(lines[i].second);
                    if (cols.size() != 2) {
                        res.errors.push_back(
                            "[rooms.csv] Dong " + std::to_string(line_no) +
                            ": Can dung 2 cot (room,capacity), nhan duoc " +
                            std::to_string(cols.size()) + " cot.");
                        continue;
                    }
                    const std::string& room_id = cols[0];
                    if (room_id.empty()) {
                        res.errors.push_back(
                            "[rooms.csv] Dong " + std::to_string(line_no) +
                            ": Ma phong bi rong.");
                        continue;
                    }
                    if (!seen_rooms.insert(room_id).second) {
                        res.errors.push_back(
                            "[rooms.csv] Dong " + std::to_string(line_no) +
                            ": Trung ma phong '" + room_id + "'.");
                        continue;
                    }
                    int capacity = 0;
                    if (!parseStrictInt(cols[1], capacity) || capacity <= 0) {
                        res.errors.push_back(
                            "[rooms.csv] Dong " + std::to_string(line_no) +
                            ": Suc chua khong hop le ('" + cols[1] + "', phai la so nguyen duong).");
                        continue;
                    }
                    Room r;
                    r.id = room_id;
                    r.capacity = capacity;
                    res.data.rooms.push_back(std::move(r));
                }
                if (res.data.rooms.empty() && res.errors.empty()) {
                    res.errors.push_back("[rooms.csv] Khong co phong hoc nao trong tep.");
                }
            }
        }
    }

    // ------------------------------------------------------------------------
    // 2. Doc va chuan hoa sessions.csv (id,subject,class,teacher,size)
    //    Chu y Yeu cau (a): Cac buoi cung mon nhung khac ma id duoc tach rieng!
    // ------------------------------------------------------------------------
    {
        std::vector<std::pair<int, std::string>> lines;
        std::string err;
        if (!readNonEmptyLines(sessions_path, lines, err)) {
            res.errors.push_back("[sessions.csv] " + err);
        } else if (lines.empty()) {
            res.errors.push_back(
                "[sessions.csv] Tep rong, thieu dong tieu de 'id,subject,class,teacher,size'.");
        } else {
            auto header = splitCsvLine(lines[0].second);
            if (!matchHeader(header, {"id", "subject", "class", "teacher", "size"})) {
                res.errors.push_back(
                    "[sessions.csv] Dong " + std::to_string(lines[0].first) +
                    ": Tieu de khong hop le (yeu cau: id,subject,class,teacher,size).");
            } else {
                std::unordered_set<std::string> seen_sessions;
                for (std::size_t i = 1; i < lines.size(); ++i) {
                    int line_no = lines[i].first;
                    auto cols = splitCsvLine(lines[i].second);
                    if (cols.size() != 5) {
                        res.errors.push_back(
                            "[sessions.csv] Dong " + std::to_string(line_no) +
                            ": Can dung 5 cot (id,subject,class,teacher,size), nhan duoc " +
                            std::to_string(cols.size()) + " cot.");
                        continue;
                    }
                    if (cols[0].empty() || cols[1].empty() || cols[2].empty() || cols[3].empty()) {
                        res.errors.push_back(
                            "[sessions.csv] Dong " + std::to_string(line_no) +
                            ": Mot trong cac truong id/subject/class/teacher bi rong.");
                        continue;
                    }
                    if (!seen_sessions.insert(cols[0]).second) {
                        res.errors.push_back(
                            "[sessions.csv] Dong " + std::to_string(line_no) +
                            ": Trung ma buoi hoc '" + cols[0] + "'.");
                        continue;
                    }
                    int size = 0;
                    if (!parseStrictInt(cols[4], size) || size <= 0) {
                        res.errors.push_back(
                            "[sessions.csv] Dong " + std::to_string(line_no) +
                            ": Si so khong hop le ('" + cols[4] + "', phai la so nguyen duong).");
                        continue;
                    }
                    Session s;
                    s.id = cols[0];
                    s.subject = cols[1];
                    s.class_name = cols[2];
                    s.teacher = cols[3];
                    s.size = size;
                    res.data.sessions.push_back(std::move(s));
                }
                if (res.data.sessions.empty() && res.errors.empty()) {
                    res.errors.push_back("[sessions.csv] Khong co buoi hoc nao trong tep.");
                }
            }
        }
    }

    // ------------------------------------------------------------------------
    // 3. Doc va chuan hoa busy.csv (teacher,day,slot)
    //    Cac ca khong co trong busy.csv mac dinh la giang vien ranh.
    // ------------------------------------------------------------------------
    {
        std::vector<std::pair<int, std::string>> lines;
        std::string err;
        if (!readNonEmptyLines(busy_path, lines, err)) {
            res.errors.push_back("[busy.csv] " + err);
        } else if (lines.empty()) {
            res.errors.push_back("[busy.csv] Tep rong, thieu dong tieu de 'teacher,day,slot'.");
        } else {
            auto header = splitCsvLine(lines[0].second);
            if (!matchHeader(header, {"teacher", "day", "slot"})) {
                res.errors.push_back(
                    "[busy.csv] Dong " + std::to_string(lines[0].first) +
                    ": Tieu de khong hop le (yeu cau: teacher,day,slot).");
            } else {
                std::set<std::tuple<std::string, int, int>> seen_busy;
                std::unordered_set<std::string> session_teachers;
                for (const auto& s : res.data.sessions) {
                    session_teachers.insert(s.teacher);
                }
                std::set<std::string> extra_teachers;

                for (std::size_t i = 1; i < lines.size(); ++i) {
                    int line_no = lines[i].first;
                    auto cols = splitCsvLine(lines[i].second);
                    if (cols.size() != 3) {
                        res.errors.push_back(
                            "[busy.csv] Dong " + std::to_string(line_no) +
                            ": Can dung 3 cot (teacher,day,slot), nhan duoc " +
                            std::to_string(cols.size()) + " cot.");
                        continue;
                    }
                    if (cols[0].empty()) {
                        res.errors.push_back(
                            "[busy.csv] Dong " + std::to_string(line_no) +
                            ": Ma giang vien bi rong.");
                        continue;
                    }
                    int day = 0;
                    int slot = 0;
                    if (!parseStrictInt(cols[1], day) || !isValidDay(day)) {
                        res.errors.push_back(
                            "[busy.csv] Dong " + std::to_string(line_no) +
                            ": Ngay khong hop le ('" + cols[1] + "', phai tu " +
                            std::to_string(MIN_DAY) + " den " + std::to_string(MAX_DAY) + ").");
                        continue;
                    }
                    if (!parseStrictInt(cols[2], slot) || !isValidSlot(slot)) {
                        res.errors.push_back(
                            "[busy.csv] Dong " + std::to_string(line_no) +
                            ": Ca hoc khong hop le ('" + cols[2] + "', phai tu " +
                            std::to_string(MIN_SLOT) + " den " + std::to_string(MAX_SLOT) + ").");
                        continue;
                    }

                    auto key = std::make_tuple(cols[0], day, slot);
                    if (!seen_busy.insert(key).second) {
                        res.warnings.push_back(
                            "[busy.csv] Dong " + std::to_string(line_no) +
                            ": Ban ghi lich ban bi trung (" + cols[0] + ", Thu " +
                            std::to_string(day) + ", Ca " + std::to_string(slot) +
                            ") -> da tu dong loai trung.");
                        continue;
                    }

                    if (!session_teachers.empty() && session_teachers.count(cols[0]) == 0) {
                        extra_teachers.insert(cols[0]);
                    }

                    BusySlot b;
                    b.teacher = cols[0];
                    b.day = day;
                    b.slot = slot;
                    res.data.busy_list.push_back(std::move(b));
                }

                for (const auto& t : extra_teachers) {
                    res.warnings.push_back(
                        "[busy.csv] Giang vien '" + t +
                        "' co trong busy.csv nhung khong co buoi day nao trong sessions.csv (van giu nguyen).");
                }
            }
        }
    }

    if (res.errors.empty()) {
        res.data.rebuildIndexes();
        res.ok = true;
    } else {
        res.ok = false;
    }

    return res;
}

ScheduleFileResult loadScheduleFromCsv(const std::string& csv_path) {
    ScheduleFileResult res;
    std::vector<std::pair<int, std::string>> lines;
    std::string err;
    if (!readNonEmptyLines(csv_path, lines, err)) {
        res.errors.push_back("[schedule.csv] " + err);
        return res;
    }
    if (lines.empty()) {
        res.errors.push_back("[schedule.csv] Tep rong, thieu tieu de 'id,day,slot,room'.");
        return res;
    }

    auto header = splitCsvLine(lines[0].second);
    if (!matchHeader(header, {"id", "day", "slot", "room"})) {
        res.errors.push_back(
            "[schedule.csv] Dong " + std::to_string(lines[0].first) +
            ": Tieu de khong hop le (yeu cau: id,day,slot,room).");
        return res;
    }

    for (std::size_t i = 1; i < lines.size(); ++i) {
        int line_no = lines[i].first;
        auto cols = splitCsvLine(lines[i].second);
        if (cols.size() != 4) {
            res.errors.push_back(
                "[schedule.csv] Dong " + std::to_string(line_no) +
                ": Can dung 4 cot (id,day,slot,room), nhan duoc " +
                std::to_string(cols.size()) + " cot.");
            continue;
        }
        if (cols[0].empty() || cols[3].empty()) {
            res.errors.push_back(
                "[schedule.csv] Dong " + std::to_string(line_no) +
                ": Ma buoi hoc hoac ma phong bi rong.");
            continue;
        }
        int day = 0;
        int slot = 0;
        if (!parseStrictInt(cols[1], day) || !parseStrictInt(cols[2], slot)) {
            res.errors.push_back(
                "[schedule.csv] Dong " + std::to_string(line_no) +
                ": Ngay/ca khong phai so nguyen hop le.");
            continue;
        }
        Assignment a;
        a.session_id = cols[0];
        a.day = day;
        a.slot = slot;
        a.room_id = cols[3];
        res.schedule.assignments.push_back(std::move(a));
    }

    res.ok = res.errors.empty();
    return res;
}

bool saveScheduleToCsv(
    const std::string& csv_path,
    const Schedule& schedule,
    std::string* error_msg) {
    std::ofstream out(csv_path);
    if (!out.is_open()) {
        if (error_msg != nullptr) {
            *error_msg = "Khong the mo tep de ghi: " + csv_path;
        }
        return false;
    }
    out << "id,day,slot,room\n";
    for (const auto& a : schedule.assignments) {
        out << a.session_id << ',' << a.day << ',' << a.slot << ',' << a.room_id << '\n';
    }
    return out.good();
}

std::vector<std::string> discoverDatasetDirectories(const std::string& root_dir) {
    std::vector<std::string> dirs;
    std::error_code ec;
    fs::path root(root_dir);
    if (!fs::exists(root, ec) || !fs::is_directory(root, ec)) {
        return dirs;
    }

    auto hasRequiredFiles = [](const fs::path& p) {
        std::error_code local_ec;
        return fs::is_regular_file(p / "sessions.csv", local_ec) &&
               fs::is_regular_file(p / "rooms.csv", local_ec) &&
               fs::is_regular_file(p / "busy.csv", local_ec);
    };

    if (hasRequiredFiles(root)) {
        dirs.push_back(root.string());
    }

    for (const auto& entry : fs::directory_iterator(root, ec)) {
        if (entry.is_directory(ec) && hasRequiredFiles(entry.path())) {
            dirs.push_back(entry.path().string());
        }
    }

    std::sort(dirs.begin(), dirs.end());
    return dirs;
}

}  // namespace tkb
