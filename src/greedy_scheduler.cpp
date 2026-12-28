// ######## [TRAM] PHAN PHU TRACH: Tran Ngoc Tram (A52868) - Tham lam, hien thi va tra cuu ########
// ============================================================================
// Thuat toan Tham lam - Tran Ngoc Tram (A52868)
//
// Duyet cac buoi theo thu tu trong sessions.csv. Moi buoi lay cho hop le dau
// tien (ca som nhat, roi den phong du cho). Khong bao gio go buoi da xep, nen
// co the bi ket va KHONG duoc ket luan vo nghiem.
// ============================================================================
#include "greedy_scheduler.h"
#include "validator.h"

#include <chrono>

namespace tkb {

// Tra ve true neu xep duoc buoi s
static bool xepBuoi(const ProblemData& data, ScheduleState& state, int s,
                    ScheduleResult& result) {
    for (int t = 0; t < TOTAL_TIMESLOTS; t++) {
        for (int r : data.suitable_rooms[s]) {
            if (state.assignByTimeIndex(s, t, r)) {
                result.nodes_visited++;
                return true;
            }
            result.conflict_count++;
        }
    }
    return false;
}

ScheduleResult runGreedyScheduler(const ProblemData& data) {
    ScheduleResult result;
    result.algorithm_name = "Greedy (Tham lam)";

    const auto start = std::chrono::steady_clock::now();

    ScheduleState state(data);
    for (int s = 0; s < (int)data.sessions.size(); s++) {
        xepBuoi(data, state, s, result);  // that bai thi bo qua, xep buoi tiep theo
    }
    result.schedule = state.toSchedule();

    const auto end = std::chrono::steady_clock::now();
    result.elapsed_ms = std::chrono::duration<double, std::milli>(end - start).count();

    finalizeAndValidateResult(data, result);
    return result;
}

}  // namespace tkb
