// ######## [KHANH] PHAN PHU TRACH: Le Gia Khanh (A48572) - Du lieu, rang buoc, chuong trinh chinh ########
#include "models.h"

#include <algorithm>
#include <set>
#include <sstream>

namespace tkb {

std::string formatDay(int day) {
    if (!isValidDay(day)) {
        return "Ngay khong hop le(" + std::to_string(day) + ")";
    }
    return "Thu " + std::to_string(day);
}

std::string formatTimeSlot(int day, int slot) {
    std::ostringstream oss;
    oss << formatDay(day) << " - Ca " << slot;
    return oss.str();
}

const Assignment* Schedule::findBySessionId(const std::string& session_id) const {
    for (const auto& a : assignments) {
        if (a.session_id == session_id) {
            return &a;
        }
    }
    return nullptr;
}

void ProblemData::rebuildIndexes() {
    classes.clear();
    teachers.clear();
    subjects.clear();
    session_index.clear();
    room_index.clear();
    class_index.clear();
    teacher_index.clear();
    subject_index.clear();
    teacher_busy.clear();
    subject_to_sessions.clear();
    suitable_rooms.clear();
    suitable_rooms_by_capacity.clear();

    std::set<std::string> class_set;
    std::set<std::string> teacher_set;
    std::set<std::string> subject_set;

    for (const auto& s : sessions) {
        class_set.insert(s.class_name);
        teacher_set.insert(s.teacher);
        subject_set.insert(s.subject);
    }
    for (const auto& b : busy_list) {
        teacher_set.insert(b.teacher);
    }

    classes.assign(class_set.begin(), class_set.end());
    teachers.assign(teacher_set.begin(), teacher_set.end());
    subjects.assign(subject_set.begin(), subject_set.end());

    for (int i = 0; i < static_cast<int>(classes.size()); ++i) {
        class_index[classes[i]] = i;
    }
    for (int i = 0; i < static_cast<int>(teachers.size()); ++i) {
        teacher_index[teachers[i]] = i;
    }
    for (int i = 0; i < static_cast<int>(subjects.size()); ++i) {
        subject_index[subjects[i]] = i;
    }

    for (int i = 0; i < static_cast<int>(rooms.size()); ++i) {
        rooms[i].room_idx = i;
        room_index[rooms[i].id] = i;
    }

    for (int i = 0; i < static_cast<int>(sessions.size()); ++i) {
        Session& s = sessions[i];
        s.session_idx = i;
        s.class_idx = class_index[s.class_name];
        s.teacher_idx = teacher_index[s.teacher];
        s.subject_idx = subject_index[s.subject];
        session_index[s.id] = i;
        subject_to_sessions[s.subject].push_back(i);
    }

    // Xay dung ma tran lich ban O(1)
    teacher_busy.assign(teachers.size(), std::array<bool, TOTAL_TIMESLOTS>{});
    for (auto& row : teacher_busy) {
        row.fill(false);
    }
    for (const auto& b : busy_list) {
        int t_idx = getTeacherIndex(b.teacher);
        int time_idx = toTimeIndex(b.day, b.slot);
        if (t_idx >= 0 && time_idx >= 0) {
            teacher_busy[t_idx][time_idx] = true;
        }
    }

    // Tien xu ly danh sach phong du suc chua cho tung buoi
    suitable_rooms.resize(sessions.size());
    suitable_rooms_by_capacity.resize(sessions.size());
    for (int i = 0; i < static_cast<int>(sessions.size()); ++i) {
        for (int r = 0; r < static_cast<int>(rooms.size()); ++r) {
            if (rooms[r].capacity >= sessions[i].size) {
                suitable_rooms[i].push_back(r);
            }
        }
        suitable_rooms_by_capacity[i] = suitable_rooms[i];
        std::sort(
            suitable_rooms_by_capacity[i].begin(),
            suitable_rooms_by_capacity[i].end(),
            [this](int lhs, int rhs) {
                if (rooms[lhs].capacity != rooms[rhs].capacity) {
                    return rooms[lhs].capacity < rooms[rhs].capacity;
                }
                return rooms[lhs].id < rooms[rhs].id;
            });
    }
}

const Session* ProblemData::findSession(const std::string& id) const {
    int idx = getSessionIndex(id);
    return (idx >= 0) ? &sessions[idx] : nullptr;
}

const Room* ProblemData::findRoom(const std::string& id) const {
    int idx = getRoomIndex(id);
    return (idx >= 0) ? &rooms[idx] : nullptr;
}

int ProblemData::getSessionIndex(const std::string& id) const {
    auto it = session_index.find(id);
    return (it != session_index.end()) ? it->second : -1;
}

int ProblemData::getRoomIndex(const std::string& id) const {
    auto it = room_index.find(id);
    return (it != room_index.end()) ? it->second : -1;
}

int ProblemData::getTeacherIndex(const std::string& teacher) const {
    auto it = teacher_index.find(teacher);
    return (it != teacher_index.end()) ? it->second : -1;
}

int ProblemData::getClassIndex(const std::string& class_name) const {
    auto it = class_index.find(class_name);
    return (it != class_index.end()) ? it->second : -1;
}

bool ProblemData::isTeacherBusy(int teacher_idx, int day, int slot) const {
    return isTeacherBusyByTimeIndex(teacher_idx, toTimeIndex(day, slot));
}

bool ProblemData::isTeacherBusyByTimeIndex(int teacher_idx, int time_idx) const {
    if (teacher_idx < 0 || teacher_idx >= static_cast<int>(teacher_busy.size())) {
        return false;
    }
    if (time_idx < 0 || time_idx >= TOTAL_TIMESLOTS) {
        return true;
    }
    return teacher_busy[teacher_idx][time_idx];
}

bool ProblemData::isTeacherBusy(const std::string& teacher, int day, int slot) const {
    int t_idx = getTeacherIndex(teacher);
    if (t_idx < 0) {
        return false;  // Khong co trong busy.csv -> mac dinh ranh
    }
    return isTeacherBusy(t_idx, day, slot);
}

bool ProblemData::roomFitsSession(int room_idx, int session_idx) const {
    if (room_idx < 0 || room_idx >= static_cast<int>(rooms.size())) {
        return false;
    }
    if (session_idx < 0 || session_idx >= static_cast<int>(sessions.size())) {
        return false;
    }
    return rooms[room_idx].capacity >= sessions[session_idx].size;
}

int ProblemData::countTeacherFreeSlots(int teacher_idx) const {
    if (teacher_idx < 0 || teacher_idx >= static_cast<int>(teacher_busy.size())) {
        return TOTAL_TIMESLOTS;
    }
    int free_count = 0;
    for (int t = 0; t < TOTAL_TIMESLOTS; ++t) {
        if (!teacher_busy[teacher_idx][t]) {
            ++free_count;
        }
    }
    return free_count;
}

int ProblemData::countSharedSubjectGroups() const {
    int count = 0;
    for (const auto& kv : subject_to_sessions) {
        if (kv.second.size() > 1) {
            ++count;
        }
    }
    return count;
}

std::string violationTypeToString(ViolationType type) {
    switch (type) {
        case ViolationType::INVALID_SESSION:
            return "INVALID_SESSION";
        case ViolationType::INVALID_ROOM:
            return "INVALID_ROOM";
        case ViolationType::INVALID_TIME:
            return "INVALID_TIME";
        case ViolationType::ROOM_TOO_SMALL:
            return "ROOM_TOO_SMALL";
        case ViolationType::TEACHER_BUSY:
            return "TEACHER_BUSY";
        case ViolationType::ROOM_CONFLICT:
            return "ROOM_CONFLICT";
        case ViolationType::CLASS_CONFLICT:
            return "CLASS_CONFLICT";
        case ViolationType::TEACHER_CONFLICT:
            return "TEACHER_CONFLICT";
        case ViolationType::DUPLICATE_SESSION:
            return "DUPLICATE_SESSION";
        case ViolationType::MISSING_SESSION:
            return "MISSING_SESSION";
    }
    return "UNKNOWN";
}

}  // namespace tkb
