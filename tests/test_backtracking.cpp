// ######## [QUANG] PHAN PHU TRACH: Nguyen Huy Quang (A53000) - Quay lui, doi chieu witness ########
// Kiem thu thuat toan Quay lui va doi chieu witness.csv - Nguyen Huy Quang (A53000)
// Chay tu thu muc goc cua du an.
#include "backtracking_scheduler.h"
#include "data_loader.h"
#include "validator.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

namespace {

int passed = 0;
int failed = 0;

void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
    ok ? ++passed : ++failed;
}

void printStats(const tkb::ScheduleResult& r, std::size_t total) {
    std::cout << "       xep " << r.schedule.size() << '/' << total
              << " | nut=" << r.nodes_visited << " | xung dot=" << r.conflict_count
              << " | quay lui=" << r.backtrack_count << " | "
              << std::fixed << std::setprecision(3) << r.elapsed_ms << " ms\n";
}

void testFeasible(const std::string& dir) {
    const auto load = tkb::loadProblemFromDirectory(dir);
    check(load.ok, dir + ": doc du lieu");
    if (!load.ok) return;

    const auto r = tkb::runBacktrackingScheduler(load.data);
    check(r.is_complete && r.is_valid && !r.proved_infeasible, dir + ": lich day du, hop le");
    printStats(r, load.data.sessions.size());

    if (!std::ifstream(dir + "/witness.csv")) return;
    const auto witness = tkb::loadScheduleFromCsv(dir + "/witness.csv");
    check(witness.ok, dir + ": doc witness.csv");
    if (!witness.ok) return;
    const auto cmp = tkb::compareWithWitness(load.data, r.schedule, witness.schedule);
    check(cmp.witness_report.is_valid_complete, dir + ": witness.csv hop le");
    check(cmp.accepted, dir + ": ket qua duoc chap nhan");
    std::cout << "       trung witness " << cmp.matching_assignments << '/'
              << load.data.sessions.size() << " buoi\n";
}

void testInfeasible(const std::string& dir) {
    const auto load = tkb::loadProblemFromDirectory(dir);
    check(load.ok, dir + ": doc du lieu");
    if (!load.ok) return;

    const auto r = tkb::runBacktrackingScheduler(load.data);
    check(!r.is_complete && r.is_valid && r.proved_infeasible, dir + ": chung minh vo nghiem");
    printStats(r, load.data.sessions.size());
}

// Khi bi cat boi max_nodes thi KHONG duoc ket luan vo nghiem.
void testNodeLimit() {
    const auto load = tkb::loadProblemFromDirectory("05_TKB/30");
    check(load.ok, "05_TKB/30: doc du lieu cho kiem thu gioi han nut");
    if (!load.ok) return;

    const auto r = tkb::runBacktrackingScheduler(load.data, 5);
    check(r.nodes_visited == 5 && !r.is_complete && r.is_valid && !r.proved_infeasible,
          "max_nodes=5: dung som va khong ket luan vo nghiem");
}

}  // namespace

int main() {
    for (const char* name : {"sample", "trap", "10", "20", "30"}) {
        testFeasible(std::string("05_TKB/") + name);
    }
    testFeasible("tests/custom_tests/same_subject_diff_id");
    testFeasible("tests/custom_tests/multi_trap");
    for (const char* name : {"no_slot", "small_room", "same_class"}) {
        testInfeasible(std::string("05_TKB/") + name);
    }
    testNodeLimit();

    std::cout << "\nTONG KET: " << passed << " PASS | " << failed << " FAIL\n";
    return failed == 0 ? 0 : 1;
}
