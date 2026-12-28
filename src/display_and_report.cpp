// ######## [TRAM] PHAN PHU TRACH: Tran Ngoc Tram (A52868) - Tham lam, hien thi va tra cuu ########
#include "display_and_report.h"

#include <iostream>

namespace tkb {

void printScheduleOverview(const ProblemData& data, const ScheduleResult& result) {
    std::cout << "\n--- KET QUA: " << result.algorithm_name << " ---\n";
    std::cout << "Bo du lieu     : " << data.dataset_name << "\n";
    std::cout << "So buoi xep    : " << result.validation.scheduled_unique_count
              << "/" << result.validation.total_sessions << "\n";
    std::cout << "Hop le (valid) : " << (result.is_valid ? "CO" : "KHONG") << "\n";
    std::cout << "Hoan chinh     : " << (result.is_complete ? "CO" : "KHONG") << "\n";
    std::cout << "Xung dot       : " << result.conflict_count << "\n";
    std::cout << "Quay lui       : " << result.backtrack_count << "\n";
    std::cout << "Thoi gian (ms) : " << result.elapsed_ms << "\n";
    if (result.proved_infeasible) {
        std::cout << "Ket luan       : VO NGHIEM (da kiem chung vet can)\n";
    }
}

namespace {

enum class Loai { LOP, GIANG_VIEN, PHONG };

// In lich cua mot lop / giang vien / phong, sap theo ngay roi den ca
void inMotLich(const ProblemData& data, const Schedule& schedule,
               Loai loai, const std::string& ma) {
    std::cout << "\n== "
              << (loai == Loai::LOP ? "Lop " : loai == Loai::GIANG_VIEN ? "Giang vien " : "Phong ")
              << ma << " ==\n";

    bool coBuoi = false;
    for (int t = 0; t < TOTAL_TIMESLOTS; t++) {
        const auto time = fromTimeIndex(t);
        for (const auto& a : schedule.assignments) {
            if (toTimeIndex(a.day, a.slot) != t) continue;

            const Session* s = data.findSession(a.session_id);
            if (s == nullptr) continue;

            const std::string& khoa = loai == Loai::LOP ? s->class_name
                                    : loai == Loai::GIANG_VIEN ? s->teacher
                                    : a.room_id;
            if (khoa != ma) continue;

            std::cout << "  Thu " << time.first << ", ca " << time.second
                      << " | buoi " << s->id << " | mon " << s->subject
                      << " | lop " << s->class_name << " | GV " << s->teacher
                      << " | phong " << a.room_id << " | si so " << s->size << "\n";
            coBuoi = true;
        }
    }
    if (!coBuoi) std::cout << "  (khong co buoi nao)\n";
}

void inLich(const ProblemData& data, const Schedule& schedule, Loai loai,
            const std::vector<std::string>& tatCa, const std::string& ma) {
    if (ma.empty()) {
        for (const auto& x : tatCa) inMotLich(data, schedule, loai, x);
        return;
    }
    for (const auto& x : tatCa) {
        if (x == ma) {
            inMotLich(data, schedule, loai, ma);
            return;
        }
    }
    std::cout << "Khong tim thay ma '" << ma << "'.\n";
}

}  // namespace

void printScheduleByClass(const ProblemData& data, const Schedule& schedule,
                          const std::string& class_name) {
    inLich(data, schedule, Loai::LOP, data.classes, class_name);
}

void printScheduleByTeacher(const ProblemData& data, const Schedule& schedule,
                            const std::string& teacher) {
    inLich(data, schedule, Loai::GIANG_VIEN, data.teachers, teacher);
}

void printScheduleByRoom(const ProblemData& data, const Schedule& schedule,
                         const std::string& room_id) {
    std::vector<std::string> phong;
    for (const auto& r : data.rooms) phong.push_back(r.id);
    inLich(data, schedule, Loai::PHONG, phong, room_id);
}

void printUnscheduledReport(const ProblemData& /*data*/, const ScheduleResult& result) {
    if (result.is_complete) {
        std::cout << "Tat ca cac buoi deu da duoc xep day du.\n";
        return;
    }
    std::cout << "Cac buoi chua xep duoc (" << result.unscheduled_sessions.size() << "):\n";
    for (const auto& obs : result.obstacles) {
        std::cout << "  - " << obs.session_id << ": " << obs.summary << "\n";
        if (!obs.blocking_sessions.empty()) {
            std::cout << "    Buoi dang chan:";
            for (const auto& b : obs.blocking_sessions) std::cout << ' ' << b;
            std::cout << "\n";
        }
    }
}

}  // namespace tkb
