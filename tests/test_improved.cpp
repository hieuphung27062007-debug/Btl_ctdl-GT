// ######## [HIEU] PHAN PHU TRACH: Phung Minh Hieu (A53123) - Kiem thu cai tien ########
// Chay tu thu muc goc cua du an.
#include "data_loader.h"
#include "improved_scheduler.h"

#include <iostream>
#include <string>

namespace {
int passed = 0;
int failed = 0;

void expect(const std::string& dir, std::size_t scheduled, bool complete) {
    const auto loaded = tkb::loadProblemFromDirectory(dir);
    bool ok = loaded.ok;
    if (ok) {
        const auto r = tkb::runImprovedScheduler(loaded.data);
        ok = r.schedule.size() == scheduled && r.is_complete == complete &&
             r.validation.is_valid_partial;
    }
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << dir << ": xep " << scheduled << " buoi\n";
    ok ? ++passed : ++failed;
}
}  // namespace

int main() {
    expect("05_TKB/sample", 2, true);
    expect("05_TKB/10", 10, true);
    expect("05_TKB/20", 20, true);
    expect("05_TKB/30", 30, true);
    expect("05_TKB/small_room", 0, false);
    expect("05_TKB/same_class", 0, false);
    expect("05_TKB/no_slot", 0, false);
    expect("05_TKB/trap", 2, true);
    expect("tests/custom_tests/multi_trap", 4, true);
    expect("tests/custom_tests/late_constraint", 6, true);
    std::cout << "TONG KET: " << passed << " PASS | " << failed << " FAIL\n";
    return failed == 0 ? 0 : 1;
}
