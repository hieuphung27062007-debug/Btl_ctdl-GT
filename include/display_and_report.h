// ######## [TRAM] PHAN PHU TRACH: Tran Ngoc Tram (A52868) - Tham lam, hien thi va tra cuu ########
#ifndef TKB_DISPLAY_AND_REPORT_H
#define TKB_DISPLAY_AND_REPORT_H

#include "models.h"

#include <string>

namespace tkb {

// ============================================================================
// MODULE: display_and_report
// Phu trach: Tran Ngoc Tram (Ma SV: A52868)
// Yeu cau (c):
//  - Hien thi va tra cuu lich theo lop, giang vien, phong (du ngay, ca, ma buoi).
//  - Liet ke cac buoi con thieu va neu ro tro ngai/tai nguyen gay xung dot khi tham lam bi ket.
// ============================================================================

// In tom tat ket qua chay thuat toan (so buoi xep duoc, tinh hop le, so xung dot, thoi gian)
void printScheduleOverview(const ProblemData& data, const ScheduleResult& result);

// Hien thi/tra cuu lich theo lop (neu class_name rong -> in tat ca cac lop)
void printScheduleByClass(
    const ProblemData& data,
    const Schedule& schedule,
    const std::string& class_name = "");

// Hien thi/tra cuu lich theo giang vien (neu teacher rong -> in tat ca giang vien)
void printScheduleByTeacher(
    const ProblemData& data,
    const Schedule& schedule,
    const std::string& teacher = "");

// Hien thi/tra cuu lich theo phong (neu room_id rong -> in tat ca phong)
void printScheduleByRoom(
    const ProblemData& data,
    const Schedule& schedule,
    const std::string& room_id = "");

// Liet ke cac buoi chua xep duoc va phan tich tro ngai cu the (result.obstacles)
void printUnscheduledReport(const ProblemData& data, const ScheduleResult& result);

}  // namespace tkb

#endif  // TKB_DISPLAY_AND_REPORT_H
