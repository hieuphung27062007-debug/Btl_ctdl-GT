// ######## [KHANH] PHAN PHU TRACH: Le Gia Khanh (A48572) - Du lieu, rang buoc, chuong trinh chinh ########
// ============================================================================
// BO KIEM THU TU DONG CHO MODULE data_loader & validator
// Tac gia: Le Gia Khanh (Ma SV: a48572) - Truong nhom
// ============================================================================

#include "data_loader.h"
#include "models.h"
#include "validator.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

namespace {

int g_passed = 0;
int g_failed = 0;

void check(bool condition, const std::string& test_name, const std::string& detail = "") {
    if (condition) {
        ++g_passed;
        std::cout << "[PASS] " << test_name << "\n";
    } else {
        ++g_failed;
        std::cerr << "[FAIL] " << test_name;
        if (!detail.empty()) {
            std::cerr << " -> " << detail;
        }
        std::cerr << "\n";
    }
}

bool hasViolationType(const std::vector<tkb::Violation>& violations, tkb::ViolationType type) {
    return std::any_of(violations.begin(), violations.end(), [type](const tkb::Violation& v) {
        return v.type == type;
    });
}

void testOfficialDatasetsLoadAndWitness() {
    std::cout << "\n--- 1. Kiem thu nap du lieu va doi chieu witness.csv tren 8 bo 05_TKB ---\n";

    const std::vector<std::string> feasible_dirs = {"sample", "trap", "10", "20", "30"};
    const std::vector<std::string> infeasible_dirs = {"no_slot", "small_room", "same_class"};

    for (const auto& name : feasible_dirs) {
        std::string dir = "05_TKB/" + name;
        auto loaded = tkb::loadProblemFromDirectory(dir);
        check(loaded.ok, "Nap bo du lieu kha thi: " + name);
        if (!loaded.ok) continue;

        auto nec = tkb::checkNecessaryConditions(loaded.data);
        check(!nec.definitely_infeasible, "Dieu kien can KHONG bao loi gia: " + name);

        auto wit = tkb::loadScheduleFromCsv(dir + "/witness.csv");
        check(wit.ok, "Doc witness.csv: " + name);
        if (wit.ok) {
            auto rep = tkb::validateSchedule(loaded.data, wit.schedule);
            check(
                rep.is_valid_complete,
                "validateSchedule(witness.csv) HOP LE HOAN CHINH: " + name,
                "violations=" + std::to_string(rep.violations.size()));
        }
    }

    for (const auto& name : infeasible_dirs) {
        std::string dir = "05_TKB/" + name;
        auto loaded = tkb::loadProblemFromDirectory(dir);
        check(loaded.ok, "Nap bo du lieu vo nghiem: " + name);
        if (!loaded.ok) continue;

        auto nec = tkb::checkNecessaryConditions(loaded.data);
        check(
            nec.definitely_infeasible && !nec.reasons.empty(),
            "checkNecessaryConditions phat hien vo nghiem: " + name);
    }
}

void testSameSubjectDifferentIdNormalization() {
    std::cout << "\n--- 2. Kiem thu tach rieng cac buoi cung mon nhung khac ma (Yeu cau a) ---\n";

    // Kiem tra tren bo 10 (B1 & B8 cung M0; B2 & B9 cung M1; B3 & B10 cung M2)
    auto ds10 = tkb::loadProblemFromDirectory("05_TKB/10");
    check(ds10.ok && ds10.data.sessions.size() == 10, "Bo 10 nap du 10 buoi rieng biet");
    check(
        ds10.data.countSharedSubjectGroups() == 3,
        "Bo 10 phat hien dung 3 mon co nhieu buoi cung mon (M0, M1, M2)");
    check(
        ds10.data.subject_to_sessions.at("M0").size() == 2,
        "Mon M0 trong bo 10 tach thanh 2 buoi rieng (B1 va B8)");

    // Kiem tra tren custom test: cung mon + cung lop + cung GV nhung khac ma + busy.csv rong
    auto custom = tkb::loadProblemFromDirectory("tests/custom_tests/same_subject_diff_id");
    check(custom.ok, "Nap custom test same_subject_diff_id (busy.csv rong hop le)");
    check(
        custom.data.sessions.size() == 3 &&
            custom.data.subject_to_sessions.at("M1").size() == 3,
        "Tach rieng 3 buoi B1, B2, B3 cung mon M1");

    auto wit = tkb::loadScheduleFromCsv("tests/custom_tests/same_subject_diff_id/witness.csv");
    check(wit.ok, "Doc witness.csv cua same_subject_diff_id");
    auto rep = tkb::validateSchedule(custom.data, wit.schedule);
    check(rep.is_valid_complete, "Lich 3 buoi cung mon M1 hop le hoan chinh");
}

void testTrapScenarioAndBacktrackingState() {
    std::cout << "\n--- 3. Kiem thu kich ban trap va thao tac assign/unassign O(1) ---\n";

    auto loaded = tkb::loadProblemFromDirectory("05_TKB/trap");
    check(loaded.ok, "Nap bo du lieu trap");
    const auto& data = loaded.data;

    int b1 = data.getSessionIndex("B1");
    int b2 = data.getSessionIndex("B2");
    int p1 = data.getRoomIndex("P1");
    check(b1 >= 0 && b2 >= 0 && p1 >= 0, "Tra cuu chi so B1, B2, P1 thanh cong");

    tkb::ScheduleState state(data);

    // Gia lap Tham lam chon B1 -> (Thu 2, Ca 1, P1) truoc
    check(state.assign(b1, 2, 1, p1), "Gia lap Greedy xep B1 vao (Thu 2, Ca 1, P1)");

    // Luc nay B2 (chi hoc duoc Thu 2, Ca 1) bi ket!
    tkb::Violation v;
    check(!state.canAssign(b2, 2, 1, p1, &v), "B2 khong the xep vao (Thu 2, Ca 1, P1)");
    check(state.countAvailablePlacements(b2) == 0, "B2 con 0 lua chon kha dung khi B1 chiem Ca 1");

    auto obs = state.diagnoseSession(b2);
    check(
        !obs.blocking_sessions.empty() && obs.blocking_sessions[0] == "B1",
        "diagnoseSession(B2) chi ra dung buoi gay can la B1");

    // Gia lap Quay lui: unassign(B1), xep B2 -> (2,1,P1), B1 -> (2,2,P1)
    check(state.unassign(b1), "Hoan tac (unassign) B1 thanh cong");
    check(state.assign(b2, 2, 1, p1), "Xep B2 vao (Thu 2, Ca 1, P1)");
    check(state.assign(b1, 2, 2, p1), "Xep B1 vao (Thu 2, Ca 2, P1)");
    check(state.isComplete(), "ScheduleState dat trang thai hoan chinh 2/2 buoi");

    tkb::Schedule solved = state.toSchedule();
    auto wit = tkb::loadScheduleFromCsv("05_TKB/trap/witness.csv");
    auto cmp = tkb::compareWithWitness(data, solved, wit.schedule);
    check(cmp.exact_match && cmp.accepted, "Lich trap khop 100% voi witness.csv va hop le");

    // Kiem thu multi_trap
    auto mtrap = tkb::loadProblemFromDirectory("tests/custom_tests/multi_trap");
    check(mtrap.ok, "Nap custom test multi_trap");
    auto mwit = tkb::loadScheduleFromCsv("tests/custom_tests/multi_trap/witness.csv");
    auto mrep = tkb::validateSchedule(mtrap.data, mwit.schedule);
    check(mrep.is_valid_complete, "witness.csv cua multi_trap hop le hoan chinh");
    // Kiem tra suitable_rooms_by_capacity sap phong P1(30) truoc P2(50) cho B1(25)
    int mb1 = mtrap.data.getSessionIndex("B1");
    int first_best_fit = mtrap.data.suitable_rooms_by_capacity[mb1][0];
    check(
        mtrap.data.rooms[first_best_fit].id == "P1",
        "suitable_rooms_by_capacity uu tien phong P1(30) nho nhat du cho cho B1(25)");
}

void testAllTenViolationTypes() {
    std::cout << "\n--- 4. Kiem thu phat hien du 10 loai vi pham rang buoc ---\n";

    tkb::ProblemData data;
    data.dataset_name = "synthetic_violations";
    data.rooms = {{"P1", 30}, {"P2", 50}};
    data.sessions = {
        {"B1", "M1", "L1", "G1", 40},
        {"B2", "M2", "L1", "G2", 25},
        {"B3", "M3", "L2", "G1", 25},
        {"B4", "M4", "L3", "G3", 25}
    };
    data.busy_list = {{"G1", 2, 1}};
    data.rebuildIndexes();

    // 1. ROOM_TOO_SMALL + TEACHER_BUSY + MISSING_SESSION
    {
        tkb::Schedule s;
        s.assignments = {{"B1", 2, 1, "P1"}};  // P1(30)<40 va G1 ban (2,1); thieu B2,B3,B4
        auto rep = tkb::validateSchedule(data, s);
        check(!rep.is_valid_partial && !rep.is_complete, "Phat hien lich loi ban phan");
        check(hasViolationType(rep.violations, tkb::ViolationType::ROOM_TOO_SMALL), "Phat hien ROOM_TOO_SMALL");
        check(hasViolationType(rep.violations, tkb::ViolationType::TEACHER_BUSY), "Phat hien TEACHER_BUSY");
        check(hasViolationType(rep.violations, tkb::ViolationType::MISSING_SESSION), "Phat hien MISSING_SESSION");
    }

    // 2. ROOM_CONFLICT + CLASS_CONFLICT
    {
        tkb::Schedule s;
        s.assignments = {
            {"B1", 2, 2, "P2"},
            {"B2", 2, 2, "P2"}  // Cung phong P2 va cung lop L1 o (2,2)
        };
        auto rep = tkb::validateSchedule(data, s);
        check(hasViolationType(rep.violations, tkb::ViolationType::ROOM_CONFLICT), "Phat hien ROOM_CONFLICT");
        check(hasViolationType(rep.violations, tkb::ViolationType::CLASS_CONFLICT), "Phat hien CLASS_CONFLICT");
    }

    // 3. TEACHER_CONFLICT
    {
        tkb::Schedule s;
        s.assignments = {
            {"B1", 2, 2, "P2"},
            {"B3", 2, 2, "P1"}  // Khac phong, khac lop, nhung trung GV G1 o (2,2)
        };
        auto rep = tkb::validateSchedule(data, s);
        check(hasViolationType(rep.violations, tkb::ViolationType::TEACHER_CONFLICT), "Phat hien TEACHER_CONFLICT");
    }

    // 4. DUPLICATE_SESSION + INVALID_SESSION + INVALID_ROOM + INVALID_TIME
    {
        tkb::Schedule s;
        s.assignments = {
            {"B4", 3, 1, "P1"},
            {"B4", 3, 2, "P1"},   // DUPLICATE_SESSION
            {"B99", 3, 3, "P1"},  // INVALID_SESSION
            {"B2", 3, 3, "P99"},  // INVALID_ROOM
            {"B3", 7, 5, "P1"}    // INVALID_TIME
        };
        auto rep = tkb::validateSchedule(data, s);
        check(hasViolationType(rep.violations, tkb::ViolationType::DUPLICATE_SESSION), "Phat hien DUPLICATE_SESSION");
        check(hasViolationType(rep.violations, tkb::ViolationType::INVALID_SESSION), "Phat hien INVALID_SESSION");
        check(hasViolationType(rep.violations, tkb::ViolationType::INVALID_ROOM), "Phat hien INVALID_ROOM");
        check(hasViolationType(rep.violations, tkb::ViolationType::INVALID_TIME), "Phat hien INVALID_TIME");
    }

    // 5. Kiem thu compareWithWitness chap nhan lich hop le khac witness
    {
        tkb::Schedule alt;
        alt.assignments = {
            {"B1", 2, 2, "P2"},
            {"B2", 2, 3, "P1"},
            {"B3", 2, 4, "P1"},
            {"B4", 2, 2, "P1"}
        };
        tkb::Schedule wit;
        wit.assignments = {
            {"B1", 3, 1, "P2"},
            {"B2", 3, 2, "P1"},
            {"B3", 3, 3, "P1"},
            {"B4", 3, 1, "P1"}
        };
        auto cmp = tkb::compareWithWitness(data, alt, wit);
        check(
            !cmp.exact_match && cmp.accepted,
            "compareWithWitness chap nhan lich hop le khac witness.csv");
    }
}

void testInvalidDataAndEdgeCases() {
    std::cout << "\n--- 5. Kiem thu du lieu loi, ca bien CSV va doc/ghi tep lich ---\n";

    auto bad = tkb::loadProblemFromDirectory("tests/custom_tests/invalid_data");
    check(!bad.ok && bad.errors.size() >= 6, "Phat hien day du cac loi trong invalid_data");

    auto missing = tkb::loadProblemFromDirectory("05_TKB/khong_ton_tai");
    check(!missing.ok && missing.errors.size() == 3, "Bao loi ro rang khi thu muc khong ton tai");

    // Kiem tra BOM, CRLF, khoang trang thua va loai trung busy.csv
    fs::path tmp_dir = fs::temp_directory_path() / "tkb_test_edge_csv";
    fs::create_directories(tmp_dir);
    {
        std::ofstream f(tmp_dir / "rooms.csv", std::ios::binary);
        f << "\xEF\xBB\xBFroom, capacity\r\n  P1 , 40 \r\n\r\n";
    }
    {
        std::ofstream f(tmp_dir / "sessions.csv", std::ios::binary);
        f << "\xEF\xBB\xBFid,subject,class,teacher,size\r\n B1 , M1 , L1 , G1 , 30 \r\n";
    }
    {
        std::ofstream f(tmp_dir / "busy.csv", std::ios::binary);
        f << "\xEF\xBB\xBFteacher,day,slot\r\nG1,2,1\r\nG1,2,1\r\n";
    }

    auto edge = tkb::loadProblemFromDirectory(tmp_dir.string());
    check(edge.ok, "Chuan hoa thanh cong tep co UTF-8 BOM, CRLF, khoang trang thua");
    check(
        edge.data.busy_list.size() == 1 && !edge.warnings.empty(),
        "Tu dong loai trung ban ghi trong busy.csv va phat canh bao");

    // Kiem tra luu va doc lai tep lich CSV
    tkb::Schedule out_sch;
    out_sch.assignments = {{"B1", 2, 2, "P1"}};
    std::string out_csv = (tmp_dir / "exported.csv").string();
    check(tkb::saveScheduleToCsv(out_csv, out_sch), "Luu lich ra tep CSV thanh cong");
    auto reloaded = tkb::loadScheduleFromCsv(out_csv);
    check(
        reloaded.ok && reloaded.schedule.size() == 1 &&
            reloaded.schedule.assignments[0].session_id == "B1" &&
            reloaded.schedule.assignments[0].day == 2 &&
            reloaded.schedule.assignments[0].slot == 2 &&
            reloaded.schedule.assignments[0].room_id == "P1",
        "Doc lai tep lich CSV da xuat khop 100%");

    fs::remove_all(tmp_dir);
}

}  // namespace

int main() {
    std::cout << "====================================================================\n";
    std::cout << "CHAY BO KIEM THU TU DONG: data_loader & validator (De tai 05_TKB)\n";
    std::cout << "====================================================================\n";

    testOfficialDatasetsLoadAndWitness();
    testSameSubjectDifferentIdNormalization();
    testTrapScenarioAndBacktrackingState();
    testAllTenViolationTypes();
    testInvalidDataAndEdgeCases();

    std::cout << "\n====================================================================\n";
    std::cout << "TONG KET KIEM THU: " << g_passed << " PASS | " << g_failed << " FAIL\n";
    std::cout << "====================================================================\n";
    return (g_failed == 0) ? 0 : 1;
}
