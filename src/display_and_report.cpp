#include "display_and_report.h"

#include <iostream>

namespace tkb {

void printScheduleOverview(const ProblemData& data, const ScheduleResult& result) {
    // TODO [Tran Ngoc Tram - A52868]: Hoan thien dinh dang bang tom tat ket qua lap lich.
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

void printScheduleByClass(
    const ProblemData& /*data*/,
    const Schedule& /*schedule*/,
    const std::string& class_name) {
    // TODO [Tran Ngoc Tram - A52868]:
    // Hien thi bang lich theo lop (day du ngay Thu 2..Thu 6, ca 1..4, ma buoi, mon, GV, phong).
    std::cout << "[STUB] printScheduleByClass('" << class_name
              << "') dang cho Tran Ngoc Tram (A52868) cai dat.\n";
}

void printScheduleByTeacher(
    const ProblemData& /*data*/,
    const Schedule& /*schedule*/,
    const std::string& teacher) {
    // TODO [Tran Ngoc Tram - A52868]:
    // Hien thi bang lich theo giang vien (day du ngay, ca, ma buoi, lop, phong; danh dau ca ban).
    std::cout << "[STUB] printScheduleByTeacher('" << teacher
              << "') dang cho Tran Ngoc Tram (A52868) cai dat.\n";
}

void printScheduleByRoom(
    const ProblemData& /*data*/,
    const Schedule& /*schedule*/,
    const std::string& room_id) {
    // TODO [Tran Ngoc Tram - A52868]:
    // Hien thi bang lich theo phong (day du ngay, ca, ma buoi, lop, si so/suc chua).
    std::cout << "[STUB] printScheduleByRoom('" << room_id
              << "') dang cho Tran Ngoc Tram (A52868) cai dat.\n";
}

void printUnscheduledReport(const ProblemData& /*data*/, const ScheduleResult& result) {
    // TODO [Tran Ngoc Tram - A52868]:
    // Trinh bay dep va ro rang danh sach buoi thieu + tai nguyen gay xung dot tu result.obstacles.
    if (result.is_complete) {
        std::cout << "Tat ca cac buoi deu da duoc xep day du.\n";
        return;
    }
    std::cout << "[STUB/BASIC] Cac buoi chua xep duoc (" << result.unscheduled_sessions.size() << "):\n";
    for (const auto& obs : result.obstacles) {
        std::cout << "  - " << obs.session_id << ": " << obs.summary << "\n";
    }
}

}  // namespace tkb
