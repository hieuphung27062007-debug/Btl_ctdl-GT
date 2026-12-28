// ######## [QUANG] PHAN PHU TRACH: Nguyen Huy Quang (A53000) - Quay lui, doi chieu witness ########
// ============================================================================
// Thuat toan Quay lui - Nguyen Huy Quang (A53000)
//
// Xep lan luot tung buoi theo thu tu trong sessions.csv. Voi moi buoi, thu cac
// ca tu som den muon, moi ca thu cac phong du cho. Neu nhanh con that bai thi
// go buoi vua xep (unassign) va thu lua chon tiep theo.
// ============================================================================
#include "backtracking_scheduler.h"
#include "validator.h"

#include <chrono>

namespace tkb {
// Du lieu dung chung cho cac buoc de quy
struct TimKiem {
    long long gioiHanNut;  // < 0: khong gioi han
    bool biCat;
    int sauNhat;           // so buoi cua lich ban phan sau nhat
    Schedule banPhan;
};

// Xep cac buoi tu vi tri s tro di (chon -> de quy -> quay lui)
static bool thu(const ProblemData& data, ScheduleState& state, int s,
                TimKiem& tk, ScheduleResult& result) {
    if (s == (int)data.sessions.size()) {
        return true;
    }

    for (int t = 0; t < TOTAL_TIMESLOTS; t++) {
        for (int k = 0; k < (int)data.suitable_rooms[s].size(); k++) {
            int r = data.suitable_rooms[s][k];
            if (!state.canAssignByTimeIndex(s, t, r)) {
                result.conflict_count++;
                continue;
            }
            if (tk.gioiHanNut >= 0 && result.nodes_visited >= tk.gioiHanNut) {
                tk.biCat = true;
                return false;
            }

            state.assignByTimeIndex(s, t, r);
            result.nodes_visited++;
            if (state.assignedCount() > tk.sauNhat) {
                tk.sauNhat = state.assignedCount();
                tk.banPhan = state.toSchedule();
            }

            if (thu(data, state, s + 1, tk, result)) {
                return true;
            }

            state.unassign(s);
            if (tk.biCat) {
                return false;
            }
            result.backtrack_count++;
        }
    }
    return false;
}

static void timLich(const ProblemData& data, long long max_nodes, ScheduleResult& result) {
    ScheduleState state(data);

    // Buoi khong co cho dat nao ngay tren lich rong => vo nghiem
    for (int s = 0; s < (int)data.sessions.size(); s++) {
        if (state.countAvailablePlacements(s) == 0) {
            result.proved_infeasible = true;
            return;
        }
    }

    TimKiem tk;
    tk.gioiHanNut = max_nodes;
    tk.biCat = false;
    tk.sauNhat = 0;

    bool found = thu(data, state, 0, tk, result);
    result.schedule = found ? state.toSchedule() : tk.banPhan;
    // Chi ket luan vo nghiem khi da duyet HET cay tim kiem
    result.proved_infeasible = !found && !tk.biCat;
}

ScheduleResult runBacktrackingScheduler(const ProblemData& data, long long max_nodes) {
    ScheduleResult result;
    result.algorithm_name = "Backtracking (Quay lui)";

    const auto start = std::chrono::steady_clock::now();
    timLich(data, max_nodes, result);
    const auto end = std::chrono::steady_clock::now();
    result.elapsed_ms = std::chrono::duration<double, std::milli>(end - start).count();

    finalizeAndValidateResult(data, result);
    return result;
}

}  // namespace tkb
