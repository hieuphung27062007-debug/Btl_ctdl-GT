// Phần của Trâm: thuật toán tham lam, tra cứu lịch, giải thích buổi còn thiếu
#pragma once
#include "tkb.h"

// Trả về chuỗi rỗng nếu đặt được, ngược lại là danh sách trở ngại
inline string blockers(const Data& d, const vector<Placement>& plan,
                       int s, int day, int slot, int room) {
    const Session& a = d.sessions[s];
    string why;
    auto add = [&](const string& t) { why += (why.empty() ? "" : "; ") + t; };
    if (d.busy.count({a.teacher, day, slot})) add("GV " + a.teacher + " bận");
    for (const auto& p : plan) {
        if (p.day != day || p.slot != slot) continue;
        const Session& b = d.sessions[p.session];
        if (b.teacher == a.teacher) add("GV " + a.teacher + " đang dạy " + b.id);
        if (b.cls == a.cls) add("lớp " + a.cls + " đang học " + b.id);
        if (p.room == room) add("phòng " + d.rooms[room].id + " đã có " + b.id);
    }
    return why;
}

// Tham lam: xét buổi theo thứ tự trong tệp, lấy (ngày, ca, phòng) hợp lệ đầu tiên,
// không quay lại sửa. O(N * 20 * R * N) với N buổi, R phòng.
inline vector<Placement> greedy(const Data& d) {
    vector<Placement> plan;
    for (int s = 0; s < (int)d.sessions.size(); ++s) {
        bool done = false;
        for (int day = 0; day < DAYS && !done; ++day)
            for (int slot = 0; slot < SLOTS && !done; ++slot)
                for (int r = 0; r < (int)d.rooms.size() && !done; ++r) {
                    if (d.rooms[r].capacity < d.sessions[s].size) continue;
                    if (blockers(d, plan, s, day, slot, r).empty()) {
                        plan.push_back({s, day, slot, r});
                        done = true;
                    }
                }
    }
    return plan;
}

// type: 1 = lớp, 2 = giảng viên, 3 = phòng. Dùng được cho cả lịch quay lui.
inline void showSchedule(const Data& d, vector<Placement> plan, int type,
                         const string& key, ostream& out = cout) {
    sort(plan.begin(), plan.end(), [](const Placement& a, const Placement& b) {
        return tie(a.day, a.slot, a.room) < tie(b.day, b.slot, b.room);
    });
    int count = 0;
    for (const auto& p : plan) {
        const Session& s = d.sessions[p.session];
        const string& value = type == 1 ? s.cls : type == 2 ? s.teacher : d.rooms[p.room].id;
        if (value != key) continue;
        out << dayName(p.day) << " | Ca " << p.slot + 1 << " | " << s.id
            << " | " << s.subject << " | Lớp " << s.cls << " | GV " << s.teacher
            << " | Phòng " << d.rooms[p.room].id << "\n";
        ++count;
    }
    if (!count) out << "Không có buổi nào của \"" << key << "\".\n";
}

inline void reportMissing(const Data& d, const vector<Placement>& plan, ostream& out = cout) {
    vector<bool> placed(d.sessions.size(), false);
    for (const auto& p : plan) placed[p.session] = true;
    int missing = (int)count(placed.begin(), placed.end(), false);
    out << "Đã xếp " << plan.size() << "/" << d.sessions.size() << " buổi.\n";
    if (!missing) return;

    for (int s = 0; s < (int)d.sessions.size(); ++s) {
        if (placed[s]) continue;
        const Session& a = d.sessions[s];
        out << "\nCHƯA XẾP: " << a.id << " (" << a.subject << ", lớp " << a.cls
            << ", GV " << a.teacher << ", sĩ số " << a.size << ")\n";

        vector<int> fit;
        for (int r = 0; r < (int)d.rooms.size(); ++r)
            if (d.rooms[r].capacity >= a.size) fit.push_back(r);
        if (fit.empty()) {
            out << "  Không phòng nào đủ " << a.size << " chỗ.\n";
            continue;
        }
        vector<pair<string, string>> groups;          // (lý do, các ca)
        for (int day = 0; day < DAYS; ++day)
            for (int slot = 0; slot < SLOTS; ++slot) {
                string why;
                for (int r : fit) {
                    string w = blockers(d, plan, s, day, slot, r);
                    why += " [" + d.rooms[r].id + ": " + (w.empty() ? "trống" : w) + "]";
                }
                string when = dayName(day) + " ca " + to_string(slot + 1);
                auto it = find_if(groups.begin(), groups.end(),
                                  [&](const pair<string, string>& g) { return g.first == why; });
                if (it == groups.end()) groups.push_back({why, when});
                else it->second += ", " + when;
            }
        for (const auto& g : groups)
            out << "  " << g.second << ":\n   " << g.first << "\n";
    }
    out << "\nTham lam bị kẹt chưa có nghĩa là vô nghiệm, cần kiểm tra bằng quay lui.\n";
}
