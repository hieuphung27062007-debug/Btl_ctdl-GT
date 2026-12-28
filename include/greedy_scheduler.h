// ######## [TRAM] PHAN PHU TRACH: Tran Ngoc Tram (A52868) - Tham lam, hien thi va tra cuu ########
#ifndef TKB_GREEDY_SCHEDULER_H
#define TKB_GREEDY_SCHEDULER_H

#include "models.h"

namespace tkb {

// ============================================================================
// MODULE: greedy_scheduler
// Phu trach: Tran Ngoc Tram (Ma SV: A52868)
// Yeu cau (b - phan 1): Cai dat thuat toan Tham lam (Greedy) de xep lich hoc.
//
// Huong dan tich hop:
//  1. Su dung ScheduleState state(data) tu "validator.h" de kiem tra rang buoc O(1).
//  2. Do thoi gian bang std::chrono::steady_clock (KHONG gom doc tep va in ket qua).
//  3. Cap nhat result.conflict_count moi khi thu mot cap (ca, phong) bi xung dot.
//  4. Truoc khi tra ve, BAT BUOC goi finalizeAndValidateResult(data, result) de:
//     - Kiem tra lai toan bo rang buoc qua module validator dung chung.
//     - Tu dong dien unscheduled_sessions va obstacles (tro ngai cu the) neu bi ket.
//  5. Greedy KHONG duoc dat result.proved_infeasible = true (phai de Quay lui kiem tra).
// ============================================================================
ScheduleResult runGreedyScheduler(const ProblemData& data);

}  // namespace tkb

#endif  // TKB_GREEDY_SCHEDULER_H
