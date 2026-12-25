#include "greedy_scheduler.h"
#include "validator.h"

#include <chrono>
#include <iostream>

namespace tkb {

ScheduleResult runGreedyScheduler(const ProblemData& data) {
    ScheduleResult result;
    result.algorithm_name = "Greedy (Tham lam)";
    result.proved_infeasible = false;

    auto start = std::chrono::steady_clock::now();

    // ========================================================================
    // TODO [Tran Ngoc Tram - A52868]: Cai dat thuat toan Tham lam tai day.
    //
    // Goi y khung suon:
    //   ScheduleState state(data);
    //   for (int s_idx = 0; s_idx < static_cast<int>(data.sessions.size()); ++s_idx) {
    //       bool placed = false;
    //       for (int t = 0; t < TOTAL_TIMESLOTS && !placed; ++t) {
    //           for (int r_idx : data.suitable_rooms[s_idx]) {
    //               if (state.canAssignByTimeIndex(s_idx, t, r_idx)) {
    //                   state.assignByTimeIndex(s_idx, t, r_idx);
    //                   placed = true;
    //                   break;
    //               } else {
    //                   ++result.conflict_count;
    //               }
    //           }
    //       }
    //       ++result.nodes_visited;
    //   }
    //   result.schedule = state.toSchedule();
    // ========================================================================
    std::cout << "[STUB] Module greedy_scheduler dang cho thanh vien Tran Ngoc Tram (A52868) cai dat.\n";

    auto end = std::chrono::steady_clock::now();
    result.elapsed_ms = std::chrono::duration<double, std::milli>(end - start).count();

    // Quy uoc nhom: bat buoc goi validator dung chung truoc khi tra ket qua
    finalizeAndValidateResult(data, result);
    return result;
}

}  // namespace tkb
