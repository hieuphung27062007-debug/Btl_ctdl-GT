// ######## [KHANH] PHAN PHU TRACH: Le Gia Khanh (A48572) - Du lieu, rang buoc, chuong trinh chinh ########
#include "validator.h"

#include <algorithm>
#include <set>
#include <sstream>
#include <unordered_map>

namespace tkb {

// ============================================================================
// ScheduleState implementation
// ============================================================================

ScheduleState::ScheduleState(const ProblemData& data) : data_(&data) {
    reset();
}

void ScheduleState::reset() {
    assigned_count_ = 0;
    session_time_.assign(data_->sessions.size(), -1);
    session_room_.assign(data_->sessions.size(), -1);

    for (int t = 0; t < TOTAL_TIMESLOTS; ++t) {
        room_occupant_[t].assign(data_->rooms.size(), -1);
        class_occupant_[t].assign(data_->classes.size(), -1);
        teacher_occupant_[t].assign(data_->teachers.size(), -1);
    }
}

bool ScheduleState::isSessionAssigned(int session_idx) const {
    if (session_idx < 0 || session_idx >= static_cast<int>(session_time_.size())) {
        return false;
    }
    return session_time_[session_idx] != -1;
}

std::pair<int, int> ScheduleState::getAssignedTimeAndRoom(int session_idx) const {
    if (!isSessionAssigned(session_idx)) {
        return {-1, -1};
    }
    return {session_time_[session_idx], session_room_[session_idx]};
}

bool ScheduleState::canAssign(
    int session_idx,
    int day,
    int slot,
    int room_idx,
    Violation* out_violation) const {
    int time_idx = toTimeIndex(day, slot);
    if (time_idx < 0) {
        if (out_violation != nullptr) {
            out_violation->type = ViolationType::INVALID_TIME;
            out_violation->session_id =
                (session_idx >= 0 && session_idx < static_cast<int>(data_->sessions.size()))
                    ? data_->sessions[session_idx].id
                    : "";
            out_violation->day = day;
            out_violation->slot = slot;
            out_violation->message =
                "Thoi gian khong hop le: ngay=" + std::to_string(day) +
                ", ca=" + std::to_string(slot) + " (yeu cau ngay 2..6, ca 1..4).";
        }
        return false;
    }
    return canAssignByTimeIndex(session_idx, time_idx, room_idx, out_violation);
}

bool ScheduleState::canAssignByTimeIndex(
    int session_idx,
    int time_idx,
    int room_idx,
    Violation* out_violation) const {
    if (session_idx < 0 || session_idx >= static_cast<int>(data_->sessions.size())) {
        if (out_violation != nullptr) {
            out_violation->type = ViolationType::INVALID_SESSION;
            out_violation->message =
                "Chi so buoi hoc khong hop le: " + std::to_string(session_idx);
        }
        return false;
    }
    if (room_idx < 0 || room_idx >= static_cast<int>(data_->rooms.size())) {
        if (out_violation != nullptr) {
            out_violation->type = ViolationType::INVALID_ROOM;
            out_violation->session_id = data_->sessions[session_idx].id;
            out_violation->message =
                "Chi so phong hoc khong hop le: " + std::to_string(room_idx);
        }
        return false;
    }
    if (time_idx < 0 || time_idx >= TOTAL_TIMESLOTS) {
        if (out_violation != nullptr) {
            out_violation->type = ViolationType::INVALID_TIME;
            out_violation->session_id = data_->sessions[session_idx].id;
            out_violation->message = "Chi so ca hoc ngoai pham vi [0..19].";
        }
        return false;
    }

    const Session& s = data_->sessions[session_idx];
    const Room& r = data_->rooms[room_idx];
    auto [day, slot] = fromTimeIndex(time_idx);

    // 1. Buoi hoc khong duoc xep trung lap
    if (session_time_[session_idx] != -1) {
        if (out_violation != nullptr) {
            out_violation->type = ViolationType::DUPLICATE_SESSION;
            out_violation->session_id = s.id;
            out_violation->day = day;
            out_violation->slot = slot;
            out_violation->room_id = r.id;
            out_violation->resource = s.id;
            out_violation->message = "Buoi " + s.id + " da duoc xep truoc do.";
        }
        return false;
    }

    // 2. Phong phai du suc chua
    if (r.capacity < s.size) {
        if (out_violation != nullptr) {
            out_violation->type = ViolationType::ROOM_TOO_SMALL;
            out_violation->session_id = s.id;
            out_violation->day = day;
            out_violation->slot = slot;
            out_violation->room_id = r.id;
            out_violation->resource = r.id;
            out_violation->message =
                "Phong " + r.id + " (suc chua " + std::to_string(r.capacity) +
                ") khong du cho cho buoi " + s.id + " (si so " + std::to_string(s.size) + ").";
        }
        return false;
    }

    // 3. Giang vien phai ranh theo busy.csv
    if (data_->isTeacherBusyByTimeIndex(s.teacher_idx, time_idx)) {
        if (out_violation != nullptr) {
            out_violation->type = ViolationType::TEACHER_BUSY;
            out_violation->session_id = s.id;
            out_violation->day = day;
            out_violation->slot = slot;
            out_violation->room_id = r.id;
            out_violation->resource = s.teacher;
            out_violation->message =
                "Giang vien " + s.teacher + " ban vao " + formatTimeSlot(day, slot) +
                " (khong the day buoi " + s.id + ").";
        }
        return false;
    }

    // 4. Khong trung phong trong cung ca
    int room_occ = room_occupant_[time_idx][room_idx];
    if (room_occ != -1) {
        if (out_violation != nullptr) {
            out_violation->type = ViolationType::ROOM_CONFLICT;
            out_violation->session_id = s.id;
            out_violation->other_session_id = data_->sessions[room_occ].id;
            out_violation->day = day;
            out_violation->slot = slot;
            out_violation->room_id = r.id;
            out_violation->resource = r.id;
            out_violation->message =
                "Trung phong " + r.id + " vao " + formatTimeSlot(day, slot) +
                ": da bi chiem boi buoi " + data_->sessions[room_occ].id + ".";
        }
        return false;
    }

    // 5. Khong trung lop trong cung ca
    int class_occ = class_occupant_[time_idx][s.class_idx];
    if (class_occ != -1) {
        if (out_violation != nullptr) {
            out_violation->type = ViolationType::CLASS_CONFLICT;
            out_violation->session_id = s.id;
            out_violation->other_session_id = data_->sessions[class_occ].id;
            out_violation->day = day;
            out_violation->slot = slot;
            out_violation->room_id = r.id;
            out_violation->resource = s.class_name;
            out_violation->message =
                "Trung lop " + s.class_name + " vao " + formatTimeSlot(day, slot) +
                ": lop dang hoc buoi " + data_->sessions[class_occ].id + ".";
        }
        return false;
    }

    // 6. Khong trung giang vien trong cung ca
    int teacher_occ = teacher_occupant_[time_idx][s.teacher_idx];
    if (teacher_occ != -1) {
        if (out_violation != nullptr) {
            out_violation->type = ViolationType::TEACHER_CONFLICT;
            out_violation->session_id = s.id;
            out_violation->other_session_id = data_->sessions[teacher_occ].id;
            out_violation->day = day;
            out_violation->slot = slot;
            out_violation->room_id = r.id;
            out_violation->resource = s.teacher;
            out_violation->message =
                "Trung giang vien " + s.teacher + " vao " + formatTimeSlot(day, slot) +
                ": GV dang day buoi " + data_->sessions[teacher_occ].id + ".";
        }
        return false;
    }

    return true;
}

bool ScheduleState::assign(
    int session_idx,
    int day,
    int slot,
    int room_idx,
    Violation* out_violation) {
    int time_idx = toTimeIndex(day, slot);
    if (time_idx < 0) {
        return canAssign(session_idx, day, slot, room_idx, out_violation);
    }
    return assignByTimeIndex(session_idx, time_idx, room_idx, out_violation);
}

bool ScheduleState::assignByTimeIndex(
    int session_idx,
    int time_idx,
    int room_idx,
    Violation* out_violation) {
    if (!canAssignByTimeIndex(session_idx, time_idx, room_idx, out_violation)) {
        return false;
    }

    const Session& s = data_->sessions[session_idx];
    session_time_[session_idx] = time_idx;
    session_room_[session_idx] = room_idx;
    room_occupant_[time_idx][room_idx] = session_idx;
    class_occupant_[time_idx][s.class_idx] = session_idx;
    teacher_occupant_[time_idx][s.teacher_idx] = session_idx;
    ++assigned_count_;
    return true;
}

bool ScheduleState::unassign(int session_idx) {
    if (!isSessionAssigned(session_idx)) {
        return false;
    }

    const Session& s = data_->sessions[session_idx];
    int time_idx = session_time_[session_idx];
    int room_idx = session_room_[session_idx];

    room_occupant_[time_idx][room_idx] = -1;
    class_occupant_[time_idx][s.class_idx] = -1;
    teacher_occupant_[time_idx][s.teacher_idx] = -1;
    session_time_[session_idx] = -1;
    session_room_[session_idx] = -1;
    --assigned_count_;
    return true;
}

std::vector<std::pair<int, int>> ScheduleState::getAvailablePlacements(int session_idx) const {
    std::vector<std::pair<int, int>> placements;
    if (session_idx < 0 || session_idx >= static_cast<int>(data_->sessions.size())) {
        return placements;
    }
    if (isSessionAssigned(session_idx)) {
        return placements;
    }

    const Session& s = data_->sessions[session_idx];
    const auto& rooms_ok = data_->suitable_rooms[session_idx];
    if (rooms_ok.empty()) {
        return placements;
    }

    for (int t = 0; t < TOTAL_TIMESLOTS; ++t) {
        if (data_->isTeacherBusyByTimeIndex(s.teacher_idx, t)) {
            continue;
        }
        if (class_occupant_[t][s.class_idx] != -1) {
            continue;
        }
        if (teacher_occupant_[t][s.teacher_idx] != -1) {
            continue;
        }
        for (int r : rooms_ok) {
            if (room_occupant_[t][r] == -1) {
                placements.emplace_back(t, r);
            }
        }
    }
    return placements;
}

int ScheduleState::countAvailablePlacements(int session_idx) const {
    if (session_idx < 0 || session_idx >= static_cast<int>(data_->sessions.size())) {
        return 0;
    }
    if (isSessionAssigned(session_idx)) {
        return 0;
    }

    const Session& s = data_->sessions[session_idx];
    const auto& rooms_ok = data_->suitable_rooms[session_idx];
    if (rooms_ok.empty()) {
        return 0;
    }

    int count = 0;
    for (int t = 0; t < TOTAL_TIMESLOTS; ++t) {
        if (data_->isTeacherBusyByTimeIndex(s.teacher_idx, t)) {
            continue;
        }
        if (class_occupant_[t][s.class_idx] != -1) {
            continue;
        }
        if (teacher_occupant_[t][s.teacher_idx] != -1) {
            continue;
        }
        for (int r : rooms_ok) {
            if (room_occupant_[t][r] == -1) {
                ++count;
            }
        }
    }
    return count;
}

ObstacleAnalysis ScheduleState::diagnoseSession(int session_idx) const {
    ObstacleAnalysis obs;
    if (session_idx < 0 || session_idx >= static_cast<int>(data_->sessions.size())) {
        obs.summary = "Ma buoi hoc khong hop le.";
        return obs;
    }

    const Session& s = data_->sessions[session_idx];
    obs.session_id = s.id;
    obs.teacher_free_slots = data_->countTeacherFreeSlots(s.teacher_idx);

    const auto& rooms_ok = data_->suitable_rooms[session_idx];
    if (rooms_ok.empty()) {
        obs.no_room_large_enough = true;
        int max_cap = 0;
        for (const auto& r : data_->rooms) {
            max_cap = std::max(max_cap, r.capacity);
        }
        std::ostringstream oss;
        oss << "Khong co phong nao du suc chua cho " << s.id
            << " (si so=" << s.size << ", phong lon nhat=" << max_cap << ").";
        obs.summary = oss.str();
        return obs;
    }

    std::set<std::string> blockers;
    std::vector<std::string> slot_details;

    for (int t = 0; t < TOTAL_TIMESLOTS; ++t) {
        if (data_->isTeacherBusyByTimeIndex(s.teacher_idx, t)) {
            ++obs.blocked_by_teacher_busy;
            continue;
        }

        auto [day, slot] = fromTimeIndex(t);
        std::vector<std::string> reasons_in_slot;

        int c_occ = class_occupant_[t][s.class_idx];
        if (c_occ != -1) {
            ++obs.blocked_by_class_conflict;
            blockers.insert(data_->sessions[c_occ].id);
            reasons_in_slot.push_back(
                "trung lop " + s.class_name + " voi " + data_->sessions[c_occ].id);
        }

        int t_occ = teacher_occupant_[t][s.teacher_idx];
        if (t_occ != -1) {
            ++obs.blocked_by_teacher_conflict;
            blockers.insert(data_->sessions[t_occ].id);
            reasons_in_slot.push_back(
                "trung GV " + s.teacher + " voi " + data_->sessions[t_occ].id);
        }

        bool any_free_room = false;
        std::vector<std::string> room_blockers;
        for (int r : rooms_ok) {
            if (room_occupant_[t][r] == -1) {
                any_free_room = true;
                break;
            }
            const std::string& occ_id = data_->sessions[room_occupant_[t][r]].id;
            room_blockers.push_back(data_->rooms[r].id + "(" + occ_id + ")");
        }
        if (!any_free_room) {
            ++obs.blocked_by_room_conflict;
            for (int r : rooms_ok) {
                blockers.insert(data_->sessions[room_occupant_[t][r]].id);
            }
            std::string rb;
            for (std::size_t i = 0; i < room_blockers.size(); ++i) {
                if (i > 0) rb += ", ";
                rb += room_blockers[i];
            }
            reasons_in_slot.push_back("het phong du cho [" + rb + "]");
        }

        if (!reasons_in_slot.empty()) {
            std::string detail = formatTimeSlot(day, slot) + ": ";
            for (std::size_t i = 0; i < reasons_in_slot.size(); ++i) {
                if (i > 0) detail += "; ";
                detail += reasons_in_slot[i];
            }
            slot_details.push_back(std::move(detail));
        }
    }

    obs.blocking_sessions.assign(blockers.begin(), blockers.end());

    std::ostringstream oss;
    if (obs.teacher_free_slots == 0) {
        oss << "GV " << s.teacher << " ban toan bo 20/20 ca trong tuan.";
    } else if (slot_details.empty()) {
        oss << "Van con ca trong kha dung cho buoi " << s.id << ".";
    } else {
        oss << "GV " << s.teacher << " chi ranh " << obs.teacher_free_slots << "/20 ca, nhung deu bi can: ";
        std::size_t limit = std::min<std::size_t>(slot_details.size(), 3);
        for (std::size_t i = 0; i < limit; ++i) {
            if (i > 0) oss << " | ";
            oss << slot_details[i];
        }
        if (slot_details.size() > limit) {
            oss << " | ... (va " << (slot_details.size() - limit) << " ca ranh khac)";
        }
    }
    obs.summary = oss.str();
    return obs;
}

Schedule ScheduleState::toSchedule() const {
    Schedule sch;
    sch.assignments.reserve(assigned_count_);
    for (int i = 0; i < static_cast<int>(data_->sessions.size()); ++i) {
        if (session_time_[i] != -1) {
            auto [day, slot] = fromTimeIndex(session_time_[i]);
            Assignment a;
            a.session_id = data_->sessions[i].id;
            a.day = day;
            a.slot = slot;
            a.room_id = data_->rooms[session_room_[i]].id;
            sch.assignments.push_back(std::move(a));
        }
    }
    return sch;
}

bool ScheduleState::loadFromSchedule(
    const Schedule& schedule,
    std::vector<Violation>* out_violations) {
    reset();
    bool all_ok = true;
    for (const auto& a : schedule.assignments) {
        int s_idx = data_->getSessionIndex(a.session_id);
        int r_idx = data_->getRoomIndex(a.room_id);
        Violation v;
        if (!assign(s_idx, a.day, a.slot, r_idx, &v)) {
            if (s_idx < 0) {
                v.type = ViolationType::INVALID_SESSION;
                v.session_id = a.session_id;
                v.message = "Ma buoi hoc '" + a.session_id + "' khong ton tai trong sessions.csv.";
            } else if (r_idx < 0) {
                v.type = ViolationType::INVALID_ROOM;
                v.session_id = a.session_id;
                v.room_id = a.room_id;
                v.message = "Ma phong '" + a.room_id + "' khong ton tai trong rooms.csv.";
            }
            all_ok = false;
            if (out_violations != nullptr) {
                out_violations->push_back(std::move(v));
            }
        }
    }
    return all_ok;
}

// ============================================================================
// Stateless Validation & Diagnostics
// ============================================================================

bool canPlaceOnSchedule(
    const ProblemData& data,
    const Schedule& current_schedule,
    const Assignment& candidate,
    std::vector<Violation>* out_violations) {
    std::vector<Violation> local_violations;

    int s_idx = data.getSessionIndex(candidate.session_id);
    int r_idx = data.getRoomIndex(candidate.room_id);

    if (s_idx < 0) {
        Violation v;
        v.type = ViolationType::INVALID_SESSION;
        v.session_id = candidate.session_id;
        v.message = "Ma buoi hoc '" + candidate.session_id + "' khong ton tai trong sessions.csv.";
        local_violations.push_back(std::move(v));
    }
    if (r_idx < 0) {
        Violation v;
        v.type = ViolationType::INVALID_ROOM;
        v.session_id = candidate.session_id;
        v.room_id = candidate.room_id;
        v.message = "Ma phong '" + candidate.room_id + "' khong ton tai trong rooms.csv.";
        local_violations.push_back(std::move(v));
    }
    if (!isValidTime(candidate.day, candidate.slot)) {
        Violation v;
        v.type = ViolationType::INVALID_TIME;
        v.session_id = candidate.session_id;
        v.day = candidate.day;
        v.slot = candidate.slot;
        v.message =
            "Thoi gian khong hop le (" + std::to_string(candidate.day) + ", " +
            std::to_string(candidate.slot) + ").";
        local_violations.push_back(std::move(v));
    }

    if (s_idx >= 0 && r_idx >= 0 && isValidTime(candidate.day, candidate.slot)) {
        const Session& s = data.sessions[s_idx];
        const Room& r = data.rooms[r_idx];

        if (r.capacity < s.size) {
            Violation v;
            v.type = ViolationType::ROOM_TOO_SMALL;
            v.session_id = s.id;
            v.day = candidate.day;
            v.slot = candidate.slot;
            v.room_id = r.id;
            v.resource = r.id;
            v.message =
                "Phong " + r.id + " (suc chua " + std::to_string(r.capacity) +
                ") khong du cho cho buoi " + s.id + " (si so " + std::to_string(s.size) + ").";
            local_violations.push_back(std::move(v));
        }

        if (data.isTeacherBusy(s.teacher_idx, candidate.day, candidate.slot)) {
            Violation v;
            v.type = ViolationType::TEACHER_BUSY;
            v.session_id = s.id;
            v.day = candidate.day;
            v.slot = candidate.slot;
            v.room_id = r.id;
            v.resource = s.teacher;
            v.message =
                "Giang vien " + s.teacher + " ban vao " +
                formatTimeSlot(candidate.day, candidate.slot) + ".";
            local_violations.push_back(std::move(v));
        }

        for (const auto& existing : current_schedule.assignments) {
            if (existing.session_id == candidate.session_id) {
                Violation v;
                v.type = ViolationType::DUPLICATE_SESSION;
                v.session_id = s.id;
                v.day = candidate.day;
                v.slot = candidate.slot;
                v.room_id = r.id;
                v.resource = s.id;
                v.message = "Buoi " + s.id + " da ton tai trong lich.";
                local_violations.push_back(std::move(v));
                continue;
            }
            if (existing.day != candidate.day || existing.slot != candidate.slot) {
                continue;
            }

            if (existing.room_id == candidate.room_id) {
                Violation v;
                v.type = ViolationType::ROOM_CONFLICT;
                v.session_id = s.id;
                v.other_session_id = existing.session_id;
                v.day = candidate.day;
                v.slot = candidate.slot;
                v.room_id = r.id;
                v.resource = r.id;
                v.message =
                    "Trung phong " + r.id + " vao " +
                    formatTimeSlot(candidate.day, candidate.slot) +
                    " voi buoi " + existing.session_id + ".";
                local_violations.push_back(std::move(v));
            }

            const Session* other = data.findSession(existing.session_id);
            if (other != nullptr) {
                if (other->class_name == s.class_name) {
                    Violation v;
                    v.type = ViolationType::CLASS_CONFLICT;
                    v.session_id = s.id;
                    v.other_session_id = other->id;
                    v.day = candidate.day;
                    v.slot = candidate.slot;
                    v.room_id = r.id;
                    v.resource = s.class_name;
                    v.message =
                        "Trung lop " + s.class_name + " vao " +
                        formatTimeSlot(candidate.day, candidate.slot) +
                        " voi buoi " + other->id + ".";
                    local_violations.push_back(std::move(v));
                }
                if (other->teacher == s.teacher) {
                    Violation v;
                    v.type = ViolationType::TEACHER_CONFLICT;
                    v.session_id = s.id;
                    v.other_session_id = other->id;
                    v.day = candidate.day;
                    v.slot = candidate.slot;
                    v.room_id = r.id;
                    v.resource = s.teacher;
                    v.message =
                        "Trung giang vien " + s.teacher + " vao " +
                        formatTimeSlot(candidate.day, candidate.slot) +
                        " voi buoi " + other->id + ".";
                    local_violations.push_back(std::move(v));
                }
            }
        }
    }

    if (out_violations != nullptr) {
        out_violations->insert(
            out_violations->end(), local_violations.begin(), local_violations.end());
    }
    return local_violations.empty();
}

ValidationReport validateSchedule(const ProblemData& data, const Schedule& schedule) {
    ValidationReport report;
    report.total_sessions = static_cast<int>(data.sessions.size());

    std::vector<int> session_occurrences(data.sessions.size(), 0);
    std::array<std::vector<std::string>, TOTAL_TIMESLOTS> room_used;
    std::array<std::vector<std::string>, TOTAL_TIMESLOTS> class_used;
    std::array<std::vector<std::string>, TOTAL_TIMESLOTS> teacher_used;

    for (int t = 0; t < TOTAL_TIMESLOTS; ++t) {
        room_used[t].assign(data.rooms.size(), "");
        class_used[t].assign(data.classes.size(), "");
        teacher_used[t].assign(data.teachers.size(), "");
    }

    for (const auto& a : schedule.assignments) {
        int s_idx = data.getSessionIndex(a.session_id);
        int r_idx = data.getRoomIndex(a.room_id);
        int time_idx = toTimeIndex(a.day, a.slot);

        bool basic_ok = true;
        if (s_idx < 0) {
            Violation v;
            v.type = ViolationType::INVALID_SESSION;
            v.session_id = a.session_id;
            v.day = a.day;
            v.slot = a.slot;
            v.room_id = a.room_id;
            v.message = "Ma buoi hoc '" + a.session_id + "' khong ton tai trong sessions.csv.";
            report.violations.push_back(std::move(v));
            basic_ok = false;
        }
        if (r_idx < 0) {
            Violation v;
            v.type = ViolationType::INVALID_ROOM;
            v.session_id = a.session_id;
            v.day = a.day;
            v.slot = a.slot;
            v.room_id = a.room_id;
            v.message = "Ma phong '" + a.room_id + "' khong ton tai trong rooms.csv.";
            report.violations.push_back(std::move(v));
            basic_ok = false;
        }
        if (time_idx < 0) {
            Violation v;
            v.type = ViolationType::INVALID_TIME;
            v.session_id = a.session_id;
            v.day = a.day;
            v.slot = a.slot;
            v.room_id = a.room_id;
            v.message =
                "Thoi gian khong hop le cho buoi '" + a.session_id + "': ngay=" +
                std::to_string(a.day) + ", ca=" + std::to_string(a.slot) + ".";
            report.violations.push_back(std::move(v));
            basic_ok = false;
        }

        if (s_idx >= 0) {
            ++session_occurrences[s_idx];
            if (session_occurrences[s_idx] > 1) {
                Violation v;
                v.type = ViolationType::DUPLICATE_SESSION;
                v.session_id = a.session_id;
                v.day = a.day;
                v.slot = a.slot;
                v.room_id = a.room_id;
                v.resource = a.session_id;
                v.message = "Buoi hoc " + a.session_id + " xuat hien nhieu hon 1 lan trong lich.";
                report.violations.push_back(std::move(v));
            }
        }

        if (!basic_ok) {
            continue;
        }

        const Session& s = data.sessions[s_idx];
        const Room& r = data.rooms[r_idx];

        // Kiem tra suc chua phong
        if (r.capacity < s.size) {
            Violation v;
            v.type = ViolationType::ROOM_TOO_SMALL;
            v.session_id = s.id;
            v.day = a.day;
            v.slot = a.slot;
            v.room_id = r.id;
            v.resource = r.id;
            v.message =
                "Phong " + r.id + " (suc chua " + std::to_string(r.capacity) +
                ") nho hon si so buoi " + s.id + " (" + std::to_string(s.size) + ").";
            report.violations.push_back(std::move(v));
        }

        // Kiem tra lich ban giang vien
        if (data.isTeacherBusyByTimeIndex(s.teacher_idx, time_idx)) {
            Violation v;
            v.type = ViolationType::TEACHER_BUSY;
            v.session_id = s.id;
            v.day = a.day;
            v.slot = a.slot;
            v.room_id = r.id;
            v.resource = s.teacher;
            v.message =
                "Giang vien " + s.teacher + " ban vao " + formatTimeSlot(a.day, a.slot) +
                " (buoi " + s.id + ").";
            report.violations.push_back(std::move(v));
        }

        // Kiem tra trung phong cung ca
        if (!room_used[time_idx][r_idx].empty()) {
            Violation v;
            v.type = ViolationType::ROOM_CONFLICT;
            v.session_id = s.id;
            v.other_session_id = room_used[time_idx][r_idx];
            v.day = a.day;
            v.slot = a.slot;
            v.room_id = r.id;
            v.resource = r.id;
            v.message =
                "Trung phong " + r.id + " vao " + formatTimeSlot(a.day, a.slot) +
                " giua buoi " + room_used[time_idx][r_idx] + " va " + s.id + ".";
            report.violations.push_back(std::move(v));
        } else {
            room_used[time_idx][r_idx] = s.id;
        }

        // Kiem tra trung lop cung ca
        if (!class_used[time_idx][s.class_idx].empty()) {
            Violation v;
            v.type = ViolationType::CLASS_CONFLICT;
            v.session_id = s.id;
            v.other_session_id = class_used[time_idx][s.class_idx];
            v.day = a.day;
            v.slot = a.slot;
            v.room_id = r.id;
            v.resource = s.class_name;
            v.message =
                "Trung lop " + s.class_name + " vao " + formatTimeSlot(a.day, a.slot) +
                " giua buoi " + class_used[time_idx][s.class_idx] + " va " + s.id + ".";
            report.violations.push_back(std::move(v));
        } else {
            class_used[time_idx][s.class_idx] = s.id;
        }

        // Kiem tra trung giang vien cung ca
        if (!teacher_used[time_idx][s.teacher_idx].empty()) {
            Violation v;
            v.type = ViolationType::TEACHER_CONFLICT;
            v.session_id = s.id;
            v.other_session_id = teacher_used[time_idx][s.teacher_idx];
            v.day = a.day;
            v.slot = a.slot;
            v.room_id = r.id;
            v.resource = s.teacher;
            v.message =
                "Trung giang vien " + s.teacher + " vao " + formatTimeSlot(a.day, a.slot) +
                " giua buoi " + teacher_used[time_idx][s.teacher_idx] + " va " + s.id + ".";
            report.violations.push_back(std::move(v));
        } else {
            teacher_used[time_idx][s.teacher_idx] = s.id;
        }
    }

    report.is_valid_partial = report.violations.empty();

    // Kiem tra tinh day du (moi buoi xuat hien dung 1 lan)
    for (int i = 0; i < static_cast<int>(data.sessions.size()); ++i) {
        if (session_occurrences[i] == 0) {
            report.missing_sessions.push_back(data.sessions[i].id);
            Violation v;
            v.type = ViolationType::MISSING_SESSION;
            v.session_id = data.sessions[i].id;
            v.resource = data.sessions[i].id;
            v.message = "Buoi hoc " + data.sessions[i].id + " chua duoc xep lich.";
            report.violations.push_back(std::move(v));
        } else {
            ++report.scheduled_unique_count;
        }
    }

    report.is_complete = report.missing_sessions.empty();
    report.is_valid_complete = report.is_valid_partial && report.is_complete;
    return report;
}

std::vector<ObstacleAnalysis> diagnoseUnscheduledSessions(
    const ProblemData& data,
    const Schedule& schedule) {
    ScheduleState state(data);
    state.loadFromSchedule(schedule, nullptr);

    std::vector<ObstacleAnalysis> results;
    for (int i = 0; i < static_cast<int>(data.sessions.size()); ++i) {
        if (!state.isSessionAssigned(i)) {
            results.push_back(state.diagnoseSession(i));
        }
    }
    return results;
}

void finalizeAndValidateResult(const ProblemData& data, ScheduleResult& result) {
    result.validation = validateSchedule(data, result.schedule);
    result.is_complete = result.validation.is_complete;
    result.is_valid = result.validation.is_valid_partial;
    result.unscheduled_sessions = result.validation.missing_sessions;
    if (!result.is_complete) {
        result.obstacles = diagnoseUnscheduledSessions(data, result.schedule);
    } else {
        result.obstacles.clear();
    }
}

NecessaryConditionReport checkNecessaryConditions(const ProblemData& data) {
    NecessaryConditionReport report;

    // 1. Kiem tra tong so buoi <= tong so cap (ca, phong)
    int max_possible = TOTAL_TIMESLOTS * static_cast<int>(data.rooms.size());
    if (static_cast<int>(data.sessions.size()) > max_possible) {
        report.definitely_infeasible = true;
        report.reasons.push_back(
            "Tong so buoi (" + std::to_string(data.sessions.size()) +
            ") vuot qua tong so slot phong trong tuan (" + std::to_string(max_possible) + ").");
    }

    // 2. Kiem tra moi buoi co it nhat 1 phong du suc chua
    int max_room_cap = 0;
    for (const auto& r : data.rooms) {
        max_room_cap = std::max(max_room_cap, r.capacity);
    }
    for (int i = 0; i < static_cast<int>(data.sessions.size()); ++i) {
        if (data.suitable_rooms[i].empty()) {
            report.definitely_infeasible = true;
            report.reasons.push_back(
                "Buoi " + data.sessions[i].id + " (si so " + std::to_string(data.sessions[i].size) +
                ") khong co phong nao du suc chua (phong lon nhat=" +
                std::to_string(max_room_cap) + ").");
        }
    }

    // 3. Kiem tra nhu cau giang vien: so buoi cua GV T <= so ca ranh cua GV T
    std::vector<int> teacher_session_count(data.teachers.size(), 0);
    for (const auto& s : data.sessions) {
        ++teacher_session_count[s.teacher_idx];
    }
    for (int t_idx = 0; t_idx < static_cast<int>(data.teachers.size()); ++t_idx) {
        int needed = teacher_session_count[t_idx];
        if (needed == 0) {
            continue;
        }
        int free_slots = data.countTeacherFreeSlots(t_idx);
        if (needed > free_slots) {
            report.definitely_infeasible = true;
            report.reasons.push_back(
                "Giang vien " + data.teachers[t_idx] + " can day " + std::to_string(needed) +
                " buoi nhung chi ranh " + std::to_string(free_slots) + "/20 ca.");
        }
    }

    // 4. Kiem tra nhu cau lop: so buoi cua lop L <= so ca phan biet ma it nhat 1 buoi cua L co GV ranh
    //    (Phat hien chinh xac truong hop same_class!)
    std::vector<int> class_session_count(data.classes.size(), 0);
    std::vector<std::array<bool, TOTAL_TIMESLOTS>> class_possible_slots(
        data.classes.size(), std::array<bool, TOTAL_TIMESLOTS>{});
    for (auto& arr : class_possible_slots) {
        arr.fill(false);
    }
    for (const auto& s : data.sessions) {
        ++class_session_count[s.class_idx];
        for (int t = 0; t < TOTAL_TIMESLOTS; ++t) {
            if (!data.isTeacherBusyByTimeIndex(s.teacher_idx, t)) {
                class_possible_slots[s.class_idx][t] = true;
            }
        }
    }
    for (int c_idx = 0; c_idx < static_cast<int>(data.classes.size()); ++c_idx) {
        int needed = class_session_count[c_idx];
        if (needed == 0) {
            continue;
        }
        int available_slots = 0;
        for (int t = 0; t < TOTAL_TIMESLOTS; ++t) {
            if (class_possible_slots[c_idx][t]) {
                ++available_slots;
            }
        }
        if (needed > available_slots) {
            report.definitely_infeasible = true;
            report.reasons.push_back(
                "Lop " + data.classes[c_idx] + " co " + std::to_string(needed) +
                " buoi hoc nhung tong so ca kha dung cua cac GV day lop nay chi la " +
                std::to_string(available_slots) + " ca (mot lop khong the hoc 2 buoi cung ca).");
        }
    }

    // 5. Kiem tra tong suc chua theo nguong si so (Hall-like capacity bound)
    std::set<int> distinct_sizes;
    for (const auto& s : data.sessions) {
        distinct_sizes.insert(s.size);
    }
    for (int sz : distinct_sizes) {
        int sessions_need_at_least = 0;
        for (const auto& s : data.sessions) {
            if (s.size >= sz) {
                ++sessions_need_at_least;
            }
        }
        int rooms_with_at_least = 0;
        for (const auto& r : data.rooms) {
            if (r.capacity >= sz) {
                ++rooms_with_at_least;
            }
        }
        int capacity_slots = rooms_with_at_least * TOTAL_TIMESLOTS;
        if (sessions_need_at_least > capacity_slots) {
            report.definitely_infeasible = true;
            report.reasons.push_back(
                "Co " + std::to_string(sessions_need_at_least) + " buoi can phong suc chua >= " +
                std::to_string(sz) + " nhung chi co toi da " + std::to_string(capacity_slots) +
                " ca-phong dap ung.");
        }
    }

    return report;
}

WitnessComparison compareWithWitness(
    const ProblemData& data,
    const Schedule& candidate,
    const Schedule& witness) {
    WitnessComparison cmp;
    cmp.candidate_report = validateSchedule(data, candidate);
    cmp.witness_report = validateSchedule(data, witness);
    cmp.accepted = cmp.candidate_report.is_valid_complete;

    std::unordered_map<std::string, Assignment> cand_map;
    for (const auto& a : candidate.assignments) {
        cand_map[a.session_id] = a;
    }
    std::unordered_map<std::string, Assignment> wit_map;
    for (const auto& a : witness.assignments) {
        wit_map[a.session_id] = a;
    }

    for (const auto& s : data.sessions) {
        auto it_c = cand_map.find(s.id);
        auto it_w = wit_map.find(s.id);
        if (it_c != cand_map.end() && it_w != wit_map.end()) {
            const auto& ca = it_c->second;
            const auto& wa = it_w->second;
            if (ca.day == wa.day && ca.slot == wa.slot && ca.room_id == wa.room_id) {
                ++cmp.matching_assignments;
            } else {
                ++cmp.different_assignments;
                std::ostringstream oss;
                oss << s.id << ": Ket qua=(" << formatTimeSlot(ca.day, ca.slot)
                    << ", " << ca.room_id << ") khac witness=("
                    << formatTimeSlot(wa.day, wa.slot) << ", " << wa.room_id << ")";
                cmp.differences.push_back(oss.str());
            }
        } else if (it_c == cand_map.end() && it_w != wit_map.end()) {
            ++cmp.different_assignments;
            cmp.differences.push_back(s.id + ": Chua duoc xep trong ket qua (witness da xep).");
        } else if (it_c != cand_map.end() && it_w == wit_map.end()) {
            ++cmp.different_assignments;
            cmp.differences.push_back(s.id + ": Co trong ket qua nhung khong co trong witness.");
        }
    }

    cmp.exact_match =
        cmp.candidate_report.is_valid_complete &&
        cmp.witness_report.is_valid_complete &&
        cmp.different_assignments == 0;
    return cmp;
}

}  // namespace tkb
