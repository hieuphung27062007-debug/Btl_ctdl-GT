// ######## [QUANG] PHAN PHU TRACH: Nguyen Huy Quang (A53000) - Quay lui, doi chieu witness ########
#ifndef TKB_BACKTRACKING_SCHEDULER_H
#define TKB_BACKTRACKING_SCHEDULER_H

#include "models.h"

namespace tkb {

// ============================================================================
// MODULE: backtracking_scheduler
// Phu trach: Nguyen Huy Quang (Ma SV: A53000)
// Yeu cau (b - phan 2):
//  - Cai dat thuat toan Quay lui (Backtracking) tim lich hoan chinh khi tham lam bi ket
//    truoc khi ket luan vo nghiem.
//  - Doi chieu ket qua voi witness.csv (dac biet truong hop trap) va kiem tra lai rang buoc.
//  - Phan tich truong hop thuc su khong co lich hop le (no_slot, small_room, same_class).
//
// Huong dan tich hop:
//  1. Su dung ScheduleState state(data) tu "validator.h" (canAssignByTimeIndex / assign / unassign).
//  2. Dem conflict_count, backtrack_count, nodes_visited va do elapsed_ms khong gom I/O.
//  3. Neu duyet het cay tim kiem (khong bi cat boi max_nodes) ma khong co nghiem ->
//     dat result.proved_infeasible = true.
//  4. Truoc khi tra ve, BAT BUOC goi finalizeAndValidateResult(data, result).
// ============================================================================
ScheduleResult runBacktrackingScheduler(const ProblemData& data, long long max_nodes = -1);

}  // namespace tkb

#endif  // TKB_BACKTRACKING_SCHEDULER_H
