// ######## [KHANH] PHAN PHU TRACH: Le Gia Khanh (A48572) - Du lieu, rang buoc, chuong trinh chinh ########
#ifndef TKB_VALIDATOR_H
#define TKB_VALIDATOR_H

#include "models.h"

#include <array>
#include <string>
#include <utility>
#include <vector>

namespace tkb {

// ============================================================================
// TANG 1: Quan ly trang thai & Kiem tra rang buoc O(1) trong luc lap lich
// Dung chung cho Greedy (Tram), Backtracking (Quang) va Improved (Hieu).
// ============================================================================
class ScheduleState {
public:
    explicit ScheduleState(const ProblemData& data);

    // Dat lai toan bo trang thai ve rong
    void reset();

    const ProblemData& data() const { return *data_; }
    int assignedCount() const { return assigned_count_; }
    bool isComplete() const { return assigned_count_ == static_cast<int>(data_->sessions.size()); }
    bool isSessionAssigned(int session_idx) const;

    // Lay vi tri da xep cua 1 buoi (tra ve {-1, -1} neu chua xep)
    std::pair<int, int> getAssignedTimeAndRoom(int session_idx) const;

    // Kiem tra O(1) co the xep session_idx vao (day, slot, room_idx) hay khong.
    // Truyen out_violation = nullptr trong vong lap nong (Backtracking) de tranh cap phat chuoi.
    bool canAssign(
        int session_idx,
        int day,
        int slot,
        int room_idx,
        Violation* out_violation = nullptr) const;

    // Phien ban nhan time_idx [0..19] truc tiep (tien cho vong lap 0..19)
    bool canAssignByTimeIndex(
        int session_idx,
        int time_idx,
        int room_idx,
        Violation* out_violation = nullptr) const;

    // Gan buoi hoc vao (day, slot, room_idx) trong O(1). Tra ve false neu vi pham rang buoc.
    bool assign(
        int session_idx,
        int day,
        int slot,
        int room_idx,
        Violation* out_violation = nullptr);

    bool assignByTimeIndex(
        int session_idx,
        int time_idx,
        int room_idx,
        Violation* out_violation = nullptr);

    // Hoan tac (go bo) buoi hoc khoi lich hien tai trong O(1) - dung cho Quay lui!
    bool unassign(int session_idx);

    // Liet ke tat ca cap (time_idx, room_idx) hop le hien tai cho session_idx
    std::vector<std::pair<int, int>> getAvailablePlacements(int session_idx) const;

    // Dem so cap (time_idx, room_idx) hop le hien tai cho session_idx (huu ich cho heuristic MRV)
    int countAvailablePlacements(int session_idx) const;

    // Phan tich tro ngai cu the tai sao session_idx chua xep duoc o trang thai hien tai
    ObstacleAnalysis diagnoseSession(int session_idx) const;

    // Chuyen trang thai hien tai thanh doi tuong Schedule (sap xep theo thu tu session_idx)
    Schedule toSchedule() const;

    // Nap mot Schedule san co vao ScheduleState (dung cho phan tich xung dot)
    bool loadFromSchedule(const Schedule& schedule, std::vector<Violation>* out_violations = nullptr);

private:
    const ProblemData* data_ = nullptr;
    int assigned_count_ = 0;

    // session_time_[s] = time_idx (0..19) hoac -1 neu chua xep
    std::vector<int> session_time_;
    // session_room_[s] = room_idx hoac -1 neu chua xep
    std::vector<int> session_room_;

    // Bang chiem dung theo tung ca [0..19]: luu session_idx dang chiem, hoac -1 neu trong
    std::array<std::vector<int>, TOTAL_TIMESLOTS> room_occupant_;
    std::array<std::vector<int>, TOTAL_TIMESLOTS> class_occupant_;
    std::array<std::vector<int>, TOTAL_TIMESLOTS> teacher_occupant_;
};

// ============================================================================
// TANG 2: Kiem tra toan bo lich dau ra & Doi chieu witness.csv
// Quy uoc nhom: Moi thuat toan deu PHAI goi validateSchedule() truoc khi xuat!
// ============================================================================

// Kiem tra nhanh mot phan cong don le tren mot Schedule hien co (stateless).
bool canPlaceOnSchedule(
    const ProblemData& data,
    const Schedule& current_schedule,
    const Assignment& candidate,
    std::vector<Violation>* out_violations = nullptr);

// Kiem tra doc lap TOAN BO 9 rang buoc tren mot Schedule:
//  1. Ma buoi hop le            2. Ma phong hop le         3. Ngay (2..6), ca (1..4) hop le
//  4. Phong du cho              5. Giang vien ranh         6. Khong trung phong cung ca
//  7. Khong trung lop cung ca   8. Khong trung GV cung ca  9. Moi buoi xuat hien dung 1 lan
ValidationReport validateSchedule(const ProblemData& data, const Schedule& schedule);

// Phan tich tro ngai cho tat ca cac buoi chua duoc xep trong mot Schedule chua hoan chinh.
std::vector<ObstacleAnalysis> diagnoseUnscheduledSessions(
    const ProblemData& data,
    const Schedule& schedule);

// Ham hoan thien va kiem chung chuan cho ScheduleResult (goi validator + dien obstacles).
void finalizeAndValidateResult(const ProblemData& data, ScheduleResult& result);

// Kiem tra nhanh cac dieu kien can de bai toan co nghiem (khong bao gio ket luan sai vo nghiem).
struct NecessaryConditionReport {
    bool definitely_infeasible = false;
    std::vector<std::string> reasons;
};

NecessaryConditionReport checkNecessaryConditions(const ProblemData& data);

// Doi chieu lich ket qua voi tep mau witness.csv (chi dung sau khi chay xong).
struct WitnessComparison {
    ValidationReport candidate_report;
    ValidationReport witness_report;
    bool exact_match = false;
    int matching_assignments = 0;
    int different_assignments = 0;
    std::vector<std::string> differences;
    bool accepted = false;  // De bai: lich khac witness van duoc chap nhan neu hop le hoan chinh
};

WitnessComparison compareWithWitness(
    const ProblemData& data,
    const Schedule& candidate,
    const Schedule& witness);

}  // namespace tkb

#endif  // TKB_VALIDATOR_H
