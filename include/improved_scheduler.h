// ######## [HIEU] PHAN PHU TRACH: Phung Minh Hieu (A53123) - Cai tien, so sanh thuc nghiem ########
#ifndef TKB_IMPROVED_SCHEDULER_H
#define TKB_IMPROVED_SCHEDULER_H

#include "models.h"

namespace tkb {

// ============================================================================
// MODULE: improved_scheduler
// Phu trach: Phung Minh Hieu (Ma SV: A53123)
// Phan cai tien:
//  - De xuat cach uu tien buoi hoc (vd: MRV - Minimum Remaining Values, Degree)
//    hoac chon phong (Best-Fit - uu tien phong du cho nho nhat) + Forward Checking
//    nham giam so lan thu lai (backtrack_count) va thoi gian chay.
//  - So sanh voi 2 cach ban dau (Greedy, Backtracking) tren cung bo du lieu,
//    ghi ro tinh day du va tinh hop le theo module validator.
// ============================================================================

struct ImprovedOptions {
    bool use_necessary_precheck = true;    // Goi checkNecessaryConditions truoc khi tim kiem
    bool use_mrv_ordering = true;          // Chon buoi co it lua chon hop le nhat truoc (MRV)
    bool use_forward_checking = true;      // Cat nhanh som neu 1 buoi chua xep mat het lua chon
    bool prefer_smallest_fit_room = true;  // Dung data.suitable_rooms_by_capacity
};

ScheduleResult runImprovedScheduler(
    const ProblemData& data,
    const ImprovedOptions& options = ImprovedOptions{});

}  // namespace tkb

#endif  // TKB_IMPROVED_SCHEDULER_H
