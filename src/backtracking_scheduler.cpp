#include "backtracking_scheduler.h"
#include "validator.h"

#include <chrono>
#include <iostream>

namespace tkb {

ScheduleResult runBacktrackingScheduler(const ProblemData& data, long long /*max_nodes*/) {
    ScheduleResult result;
    result.algorithm_name = "Backtracking (Quay lui)";
    result.proved_infeasible = false;

    auto start = std::chrono::steady_clock::now();

    // ========================================================================
    // TODO [Nguyen Huy Quang - A53000]: Cai dat thuat toan Quay lui tai day.
    //
    // Goi y khung suon:
    //   ScheduleState state(data);
    //   // Ham de quy backtrack(int idx):
    //   //   if (idx == (int)data.sessions.size()) return true;
    //   //   for (int t = 0; t < TOTAL_TIMESLOTS; ++t) {
    //   //       for (int r_idx : data.suitable_rooms[idx]) {
    //   //           ++result.nodes_visited;
    //   //           if (state.assignByTimeIndex(idx, t, r_idx)) {
    //   //               if (backtrack(idx + 1)) return true;
    //   //               state.unassign(idx);
    //   //               ++result.backtrack_count;
    //   //           } else {
    //   //               ++result.conflict_count;
    //   //           }
    //   //       }
    //   //   }
    //   //   return false;
    //   // Neu backtrack(0) == false va khong cham gioi han max_nodes:
    //   //   result.proved_infeasible = true;
    // ========================================================================
    std::cout << "[STUB] Module backtracking_scheduler dang cho thanh vien Nguyen Huy Quang (A53000) cai dat.\n";

    auto end = std::chrono::steady_clock::now();
    result.elapsed_ms = std::chrono::duration<double, std::milli>(end - start).count();

    // Quy uoc nhom: bat buoc goi validator dung chung truoc khi tra ket qua
    finalizeAndValidateResult(data, result);
    return result;
}

}  // namespace tkb
