#include "improved_scheduler.h"
#include "validator.h"

#include <chrono>
#include <iostream>

namespace tkb {

ScheduleResult runImprovedScheduler(
    const ProblemData& data,
    const ImprovedOptions& /*options*/) {
    ScheduleResult result;
    result.algorithm_name = "Improved (Cai tien Heuristic)";
    result.proved_infeasible = false;

    auto start = std::chrono::steady_clock::now();

    // ========================================================================
    // TODO [Phung Minh Hieu - A53123]: Cai dat phien ban cai tien tai day.
    //
    // Cac tien ich san co tu data_loader & validator:
    //  - checkNecessaryConditions(data): phat hien som ca vo nghiem hien nhien.
    //  - state.countAvailablePlacements(s_idx): tinh bac tu do cho heuristic MRV.
    //  - data.suitable_rooms_by_capacity[s_idx]: thu tu phong Best-Fit (du cho nho nhat).
    //  - Forward Checking: sau khi state.assignByTimeIndex(...), kiem tra moi buoi
    //    chua xep van con countAvailablePlacements(other) > 0 truoc khi de quy sau hon.
    // ========================================================================
    std::cout << "[STUB] Module improved_scheduler dang cho thanh vien Phung Minh Hieu (A53123) cai dat.\n";

    auto end = std::chrono::steady_clock::now();
    result.elapsed_ms = std::chrono::duration<double, std::milli>(end - start).count();

    // Quy uoc nhom: bat buoc goi validator dung chung truoc khi tra ket qua
    finalizeAndValidateResult(data, result);
    return result;
}

}  // namespace tkb
