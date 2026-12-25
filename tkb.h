// Cấu trúc dữ liệu dùng chung và phần đọc CSV
#pragma once
#include <algorithm>
#include <fstream>
#include <iostream>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>
using namespace std;

const int DAYS = 5, SLOTS = 4;

struct Session { string id, subject, cls, teacher; int size; };
struct Room { string id; int capacity; };
struct Placement { int session, day, slot, room; };   // day 0..4, slot 0..3

struct Data {
    vector<Session> sessions;
    vector<Room> rooms;
    set<tuple<string, int, int>> busy;                // (giảng viên, day, slot)
};

inline string dayName(int d) { return "Thứ " + to_string(d + 2); }

inline string trim(const string& s) {
    size_t a = s.find_first_not_of(" \t\r\n\""), b = s.find_last_not_of(" \t\r\n\"");
    return a == string::npos ? "" : s.substr(a, b - a + 1);
}

// Đọc CSV, bỏ dòng tiêu đề. Không hỗ trợ dấu phẩy nằm trong ô.
inline vector<vector<string>> readCsv(const string& path, size_t cols) {
    ifstream f(path);
    if (!f) throw runtime_error("Không mở được " + path);
    vector<vector<string>> rows;
    string line, cell;
    getline(f, line);
    for (int no = 2; getline(f, line); ++no) {
        if (trim(line).empty()) continue;
        stringstream ss(line);
        vector<string> row;
        while (getline(ss, cell, ',')) row.push_back(trim(cell));
        if (row.size() < cols) throw runtime_error(path + ": thiếu cột ở dòng " + to_string(no));
        rows.push_back(row);
    }
    return rows;
}

inline int toInt(const string& s, const string& what) {
    size_t used = 0;
    int v = 0;
    try { v = stoi(s, &used); } catch (...) { used = 0; }
    if (used == 0 || used != s.size()) throw runtime_error(what + " không hợp lệ: " + s);
    return v;
}

// Nhận 2..6, T2..T6, Mon..Fri
inline int parseDay(string s) {
    const char* en[] = {"Mon", "Tue", "Wed", "Thu", "Fri"};
    for (int d = 0; d < DAYS; ++d) if (s.rfind(en[d], 0) == 0) return d;
    if (!s.empty() && s[0] == 'T') s = s.substr(1);
    int v = toInt(s, "Ngày");
    if (v < 2 || v > 6) throw runtime_error("Ngày ngoài khoảng thứ 2-6: " + s);
    return v - 2;
}

// GIẢ ĐỊNH thứ tự cột:
//   sessions.csv: id,subject,class,teacher,size
//   rooms.csv   : room,capacity
//   busy.csv    : teacher,day,slot
inline Data loadData(const string& dir) {
    Data data;
    set<string> ids;
    for (auto& r : readCsv(dir + "/sessions.csv", 5)) {
        if (!ids.insert(r[0]).second) throw runtime_error("Trùng mã buổi: " + r[0]);
        data.sessions.push_back({r[0], r[1], r[2], r[3], toInt(r[4], "Sĩ số")});
    }
    for (auto& r : readCsv(dir + "/rooms.csv", 2))
        data.rooms.push_back({r[0], toInt(r[1], "Sức chứa")});
    for (auto& r : readCsv(dir + "/busy.csv", 3)) {
        int slot = toInt(r[2], "Ca");
        if (slot < 1 || slot > SLOTS) throw runtime_error("Ca ngoài khoảng 1-4: " + r[2]);
        data.busy.insert({r[0], parseDay(r[1]), slot - 1});
    }
    return data;
}
