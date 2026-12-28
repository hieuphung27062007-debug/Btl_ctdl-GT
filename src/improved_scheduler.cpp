// ######## [HIEU] PHAN PHU TRACH: Phung Minh Hieu (A53123) - Cai tien, so sanh thuc nghiem ########
// ============================================================================
// Thuat toan Cai tien - Phung Minh Hieu (A53123)
//
// Y tuong don gian:
//   1. Kiem tra nhanh dieu kien can -> phat hien som bai toan vo nghiem.
//   2. MRV + Forward Checking: luon chon buoi con it cho nhat de xep truoc;
//      neu co buoi nao het cho (0 lua chon) thi quay lui ngay.
//   3. Best-Fit: chon phong nho nhat du suc chua (da sap xep san trong data).
// ============================================================================
#include "improved_scheduler.h"
#include "validator.h"

#include <chrono>

namespace tkb {

// Chon buoi chua xep co it vi tri hop le nhat (MRV).
// Tra ve -1 neu phat hien co buoi het cho (Forward Checking).
static int chonBuoiTiepTheo(const ProblemData& data, const ScheduleState& state) {
    int n = (int)data.sessions.size();
    int chon = -1;
    int min_cho = 999999;

    for (int i = 0; i < n; i++) {
        if (state.isSessionAssigned(i)) {
            continue;
        }

        int so_cho = state.countAvailablePlacements(i);
        if (so_cho == 0) {
            return -1;  // Co buoi khong con cho dat -> quay lui ngay
        }

        // Uu tien buoi it cho nhat; neu bang nhau thi uu tien buoi si so lon hon
        if (chon == -1 || so_cho < min_cho ||
            (so_cho == min_cho && data.sessions[i].size > data.sessions[chon].size)) {
            min_cho = so_cho;
            chon = i;
        }
    }
    return chon;
}

// Ham de quy quay lui cai tien
static bool thuXep(
    const ProblemData& data,
    ScheduleState& state,
    int& sau_nhat,
    Schedule& lich_tot_nhat,
    ScheduleResult& result) {

    // Xep du tat ca cac buoi -> thanh cong
    if (state.assignedCount() == (int)data.sessions.size()) {
        return true;
    }

    int s = chonBuoiTiepTheo(data, state);
    if (s == -1) {
        return false;
    }

    int gv = data.sessions[s].teacher_idx;
    int so_phong = (int)data.suitable_rooms_by_capacity[s].size();

    // Duyet 20 ca trong tuan (Thu 2..6, Ca 1..4)
    for (int t = 0; t < TOTAL_TIMESLOTS; t++) {
        // Bo qua nhanh cac ca giang vien da bao ban trong busy.csv
        if (data.isTeacherBusyByTimeIndex(gv, t)) {
            // Van tinh la xung dot de so sanh cong bang voi Greedy/Backtracking
            result.conflict_count += so_phong;
            continue;
        }

        // Best-Fit: thu cac phong du cho tu nho den lon
        for (int k = 0; k < so_phong; k++) {
            int r = data.suitable_rooms_by_capacity[s][k];

            if (!state.canAssignByTimeIndex(s, t, r)) {
                result.conflict_count++;
                continue;
            }

            // Thu xep buoi s vao ca t, phong r
            state.assignByTimeIndex(s, t, r);
            result.nodes_visited++;

            // Luu lich ban phan tot nhat phong truong hop vo nghiem
            if (state.assignedCount() > sau_nhat) {
                sau_nhat = state.assignedCount();
                lich_tot_nhat = state.toSchedule();
            }

            // De quy xep cac buoi con lai
            if (thuXep(data, state, sau_nhat, lich_tot_nhat, result)) {
                return true;
            }

            // Go ra de thu phuong an khac (quay lui)
            state.unassign(s);
            result.backtrack_count++;
        }
    }

    return false;
}

ScheduleResult runImprovedScheduler(
    const ProblemData& data,
    const ImprovedOptions& /*options*/) {

    ScheduleResult result;
    result.algorithm_name = "Improved (MRV+FC)";
    result.proved_infeasible = false;

    auto start = std::chrono::steady_clock::now();

    // Buoc 1: Kiem tra nhanh dieu kien can de loai som ca vo nghiem
    NecessaryConditionReport dieu_kien = checkNecessaryConditions(data);
    if (dieu_kien.definitely_infeasible) {
        result.proved_infeasible = true;
    } else {
        ScheduleState state(data);
        int sau_nhat = 0;
        Schedule lich_tot_nhat;

        bool thanh_cong = thuXep(data, state, sau_nhat, lich_tot_nhat, result);
        if (thanh_cong) {
            result.schedule = state.toSchedule();
            result.proved_infeasible = false;
        } else {
            result.schedule = lich_tot_nhat;
            result.proved_infeasible = true;
        }
    }

    auto end = std::chrono::steady_clock::now();
    result.elapsed_ms = std::chrono::duration<double, std::milli>(end - start).count();

    // Quy uoc nhom: bat buoc goi validator dung chung truoc khi tra ket qua
    finalizeAndValidateResult(data, result);
    return result;
}

}  // namespace tkb
