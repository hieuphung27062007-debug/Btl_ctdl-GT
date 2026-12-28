// ######## [KHANH] PHAN PHU TRACH: Le Gia Khanh (A48572) - Du lieu, rang buoc, chuong trinh chinh ########
// ============================================================================
// DE TAI 05 (05_TKB): SAP XEP THOI KHOA BIEU
// Khung chuong trinh chinh (main.cpp)
// Phu trach: Le Gia Khanh (Ma SV: a48572) - Truong nhom & Du lieu / Rang buoc
// ============================================================================

#include "backtracking_scheduler.h"
#include "benchmark.h"
#include "data_loader.h"
#include "display_and_report.h"
#include "greedy_scheduler.h"
#include "improved_scheduler.h"
#include "models.h"
#include "validator.h"

#include <filesystem>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace fs = std::filesystem;

namespace {

void configureConsoleUtf8() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

void printSeparator(char ch = '=', int width = 76) {
    std::cout << std::string(width, ch) << "\n";
}

void printDatasetSummary(const tkb::ProblemData& data) {
    printSeparator();
    std::cout << "TONG QUAN DU LIEU DA CHUAN HOA: " << data.dataset_name << "\n";
    if (!data.dataset_dir.empty()) {
        std::cout << "Thu muc : " << data.dataset_dir << "\n";
    }
    printSeparator('-');
    std::cout << "So phong hoc       : " << data.rooms.size() << "\n";
    std::cout << "So buoi hoc        : " << data.sessions.size() << "\n";
    std::cout << "So lop             : " << data.classes.size() << "\n";
    std::cout << "So giang vien      : " << data.teachers.size() << "\n";
    std::cout << "So mon hoc         : " << data.subjects.size() << "\n";
    std::cout << "So ban ghi GV ban  : " << data.busy_list.size() << "\n";

    std::cout << "\n[1] Danh sach phong (rooms.csv):\n";
    for (const auto& r : data.rooms) {
        std::cout << "  - " << std::left << std::setw(6) << r.id
                  << " | Suc chua: " << r.capacity << "\n";
    }

    std::cout << "\n[2] Danh sach buoi hoc (sessions.csv):\n";
    std::cout << "  " << std::left << std::setw(8) << "MaBuoi"
              << std::setw(8) << "Mon"
              << std::setw(8) << "Lop"
              << std::setw(8) << "GV"
              << std::setw(8) << "SiSo"
              << "Phong du cho\n";
    for (const auto& s : data.sessions) {
        std::cout << "  " << std::left << std::setw(8) << s.id
                  << std::setw(8) << s.subject
                  << std::setw(8) << s.class_name
                  << std::setw(8) << s.teacher
                  << std::setw(8) << s.size;
        const auto& rooms_ok = data.suitable_rooms[s.session_idx];
        if (rooms_ok.empty()) {
            std::cout << "(KHONG CO PHONG DU CHO!)";
        } else {
            for (std::size_t i = 0; i < rooms_ok.size(); ++i) {
                if (i > 0) std::cout << ", ";
                std::cout << data.rooms[rooms_ok[i]].id;
            }
        }
        std::cout << "\n";
    }

    int shared_groups = data.countSharedSubjectGroups();
    if (shared_groups > 0) {
        std::cout << "\n[3] Cac mon co nhieu buoi cung mon nhung khac ma (da tach rieng):\n";
        for (const auto& sub : data.subjects) {
            const auto& idxs = data.subject_to_sessions.at(sub);
            if (idxs.size() > 1) {
                std::cout << "  - Mon " << sub << " (" << idxs.size() << " buoi rieng): ";
                for (std::size_t i = 0; i < idxs.size(); ++i) {
                    if (i > 0) std::cout << ", ";
                    const auto& s = data.sessions[idxs[i]];
                    std::cout << s.id << "(" << s.class_name << "/" << s.teacher << ")";
                }
                std::cout << "\n";
            }
        }
    }

    std::cout << "\n[4] Tom tat do ranh cua giang vien (tu busy.csv, tong 20 ca/tuan):\n";
    for (int t_idx = 0; t_idx < static_cast<int>(data.teachers.size()); ++t_idx) {
        int free_slots = data.countTeacherFreeSlots(t_idx);
        std::cout << "  - " << std::left << std::setw(6) << data.teachers[t_idx]
                  << ": Ranh " << std::right << std::setw(2) << free_slots
                  << "/20 ca (Ban " << std::setw(2) << (tkb::TOTAL_TIMESLOTS - free_slots)
                  << " ca)\n";
    }

    auto nec = tkb::checkNecessaryConditions(data);
    std::cout << "\n[5] Kiem tra nhanh dieu kien can (validator):\n";
    if (!nec.definitely_infeasible) {
        std::cout << "  -> DAT tat ca dieu kien can (chua phat hien vo nghiem hien nhien).\n";
    } else {
        std::cout << "  -> PHAT HIEN CHAC CHAN VO NGHIEM:\n";
        for (const auto& reason : nec.reasons) {
            std::cout << "     * " << reason << "\n";
        }
    }
    printSeparator();
}

void printValidationReportDetails(const tkb::ValidationReport& report, const std::string& title) {
    printSeparator('-');
    std::cout << "BAO CAO KIEM TRA RANG BUOC: " << title << "\n";
    std::cout << "  - So buoi hop le duy nhat : " << report.scheduled_unique_count
              << "/" << report.total_sessions << "\n";
    std::cout << "  - Hop le cuc bo (partial) : " << (report.is_valid_partial ? "DAT" : "LOI") << "\n";
    std::cout << "  - Day du 100% (complete)  : " << (report.is_complete ? "DAT" : "CHUA DU") << "\n";
    std::cout << "  - Ket luan tong the       : "
              << (report.is_valid_complete ? "HOP LE HOAN CHINH" : "KHONG HOP LE / CHUA HOAN CHINH")
              << "\n";

    if (!report.violations.empty()) {
        std::cout << "  - Danh sach vi pham (" << report.violations.size() << "):\n";
        for (const auto& v : report.violations) {
            std::cout << "    [" << tkb::violationTypeToString(v.type) << "] "
                      << v.message << "\n";
        }
    }
    printSeparator('-');
}

void printLoadDiagnostics(const tkb::LoadResult& loaded) {
    if (!loaded.warnings.empty()) {
        std::cout << "[Canh bao khi nap du lieu]:\n";
        for (const auto& w : loaded.warnings) {
            std::cout << "  ! " << w << "\n";
        }
    }
    if (!loaded.errors.empty()) {
        std::cout << "[Loi khi nap du lieu]:\n";
        for (const auto& e : loaded.errors) {
            std::cout << "  x " << e << "\n";
        }
    }
}

void printFailureDetails(const tkb::ProblemData& data, const tkb::ScheduleResult& result) {
    if (result.is_complete) {
        return;
    }
    if (result.proved_infeasible && result.schedule.empty()) {
        auto nec = tkb::checkNecessaryConditions(data);
        if (nec.definitely_infeasible && !nec.reasons.empty()) {
            std::cout << "Ly do vo nghiem (kiem tra dieu kien can):\n";
            for (const auto& reason : nec.reasons) {
                std::cout << "  * " << reason << "\n";
            }
            return;
        }
    }
    tkb::printUnscheduledReport(data, result);
}

bool loadDatasetInteractive(tkb::ProblemData& current_data, bool& has_data) {
    std::vector<std::string> dirs;
    auto builtin = tkb::discoverDatasetDirectories("05_TKB");
    auto custom = tkb::discoverDatasetDirectories("tests/custom_tests");
    dirs.insert(dirs.end(), builtin.begin(), builtin.end());
    dirs.insert(dirs.end(), custom.begin(), custom.end());

    std::cout << "\nChon bo du lieu:\n";
    for (std::size_t i = 0; i < dirs.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << dirs[i] << "\n";
    }
    std::cout << "  0. Nhap duong dan thu muc du lieu moi bat ky\n";
    std::cout << "Lua chon cua ban: ";

    std::string choice_str;
    if (!std::getline(std::cin, choice_str)) {
        return false;
    }

    int choice = -1;
    std::string target_dir;
    if (tkb::parseStrictInt(choice_str, choice) && choice >= 1 &&
        choice <= static_cast<int>(dirs.size())) {
        target_dir = dirs[choice - 1];
    } else if (choice == 0) {
        std::cout << "Nhap duong dan thu muc chua sessions.csv, rooms.csv, busy.csv: ";
        if (!std::getline(std::cin, target_dir)) {
            return false;
        }
        target_dir = tkb::trimWhitespace(target_dir);
    } else {
        std::cout << "Lua chon khong hop le.\n";
        return false;
    }

    tkb::LoadResult loaded = tkb::loadProblemFromDirectory(target_dir);
    printLoadDiagnostics(loaded);
    if (!loaded.ok) {
        std::cout << "Nap du lieu THAT BAI.\n";
        return false;
    }

    current_data = std::move(loaded.data);
    has_data = true;
    std::cout << "Da nap thanh cong bo du lieu '" << current_data.dataset_name << "' ("
              << current_data.sessions.size() << " buoi, "
              << current_data.rooms.size() << " phong, "
              << current_data.busy_list.size() << " ban ghi ban).\n";
    return true;
}

int runCliMode(int argc, char* argv[]) {
    std::string cmd = argv[1];
    if (cmd == "--help" || cmd == "-h") {
        std::cout
            << "Cach dung:\n"
            << "  tkb_app                              Chay che do menu tuong tac\n"
            << "  tkb_app --inspect <dataset_dir>      Doc, chuan hoa va phan tich bo du lieu\n"
            << "  tkb_app --validate <dir> <csv_path>  Kiem tra mot tep lich CSV tren bo du lieu\n"
            << "  tkb_app --check-all <root_dir>       Nap & kiem tra witness.csv toan bo thu muc\n"
            << "  tkb_app --algo <greedy|backtracking|improved> <dataset_dir>\n";
        return 0;
    }

    if (cmd == "--inspect" && argc >= 3) {
        auto loaded = tkb::loadProblemFromDirectory(argv[2]);
        printLoadDiagnostics(loaded);
        if (!loaded.ok) {
            return 1;
        }
        printDatasetSummary(loaded.data);
        return 0;
    }

    if (cmd == "--validate" && argc >= 4) {
        auto loaded = tkb::loadProblemFromDirectory(argv[2]);
        printLoadDiagnostics(loaded);
        if (!loaded.ok) {
            return 1;
        }
        auto sch_file = tkb::loadScheduleFromCsv(argv[3]);
        if (!sch_file.ok) {
            for (const auto& e : sch_file.errors) {
                std::cerr << e << "\n";
            }
            return 1;
        }
        auto report = tkb::validateSchedule(loaded.data, sch_file.schedule);
        printValidationReportDetails(report, argv[3]);
        return report.is_valid_complete ? 0 : 2;
    }

    if (cmd == "--check-all" && argc >= 3) {
        auto dirs = tkb::discoverDatasetDirectories(argv[2]);
        if (dirs.empty()) {
            std::cerr << "Khong tim thay thu muc du lieu hop le nao trong: " << argv[2] << "\n";
            return 1;
        }
        bool all_ok = true;
        printSeparator();
        std::cout << "KIEM TRA TOAN BO BO DU LIEU TRONG: " << argv[2] << "\n";
        printSeparator('-');
        for (const auto& dir : dirs) {
            auto loaded = tkb::loadProblemFromDirectory(dir);
            if (!loaded.ok) {
                std::cout << "[LOI NAP] " << dir << "\n";
                printLoadDiagnostics(loaded);
                all_ok = false;
                continue;
            }
            auto nec = tkb::checkNecessaryConditions(loaded.data);
            fs::path witness_path = fs::path(dir) / "witness.csv";
            std::cout << std::left << std::setw(14) << loaded.data.dataset_name
                      << " | Buoi=" << std::setw(3) << loaded.data.sessions.size()
                      << " Phong=" << std::setw(2) << loaded.data.rooms.size()
                      << " | DieuKienCan=" << std::setw(11)
                      << (nec.definitely_infeasible ? "VO NGHIEM" : "KHA THI");

            if (fs::is_regular_file(witness_path)) {
                auto wit = tkb::loadScheduleFromCsv(witness_path.string());
                if (!wit.ok) {
                    std::cout << " | witness.csv: LOI DOC\n";
                    all_ok = false;
                } else {
                    auto rep = tkb::validateSchedule(loaded.data, wit.schedule);
                    std::cout << " | witness.csv: "
                              << (rep.is_valid_complete ? "HOP LE HOAN CHINH" : "VI PHAM")
                              << "\n";
                    if (!rep.is_valid_complete) {
                        all_ok = false;
                    }
                }
            } else {
                std::cout << " | (khong co witness.csv)\n";
            }
        }
        printSeparator();
        return all_ok ? 0 : 1;
    }

    if (cmd == "--algo" && argc >= 4) {
        const std::string algo = argv[2];
        if (algo != "greedy" && algo != "backtracking" && algo != "improved") {
            std::cerr << "Thuat toan phai la: greedy, backtracking hoac improved.\n";
            return 1;
        }
        auto loaded = tkb::loadProblemFromDirectory(argv[3]);
        printLoadDiagnostics(loaded);
        if (!loaded.ok) {
            return 1;
        }
        const tkb::ScheduleResult result =
            algo == "greedy"       ? tkb::runGreedyScheduler(loaded.data)
            : algo == "backtracking" ? tkb::runBacktrackingScheduler(loaded.data)
                                     : tkb::runImprovedScheduler(loaded.data);
        tkb::printScheduleOverview(loaded.data, result);
        if (!result.schedule.empty()) {
            tkb::printScheduleByClass(loaded.data, result.schedule);
        }
        if (!result.is_complete) {
            printFailureDetails(loaded.data, result);
        }
        if (result.is_complete && result.is_valid) {
            return 0;
        }
        return result.proved_infeasible ? 3 : 2;
    }

    std::cerr << "Tham so khong hop le. Dung '--help' de xem huong dan.\n";
    return 1;
}

}  // namespace

int main(int argc, char* argv[]) {
    configureConsoleUtf8();

    if (argc > 1) {
        return runCliMode(argc, argv);
    }

    tkb::ProblemData current_data;
    bool has_data = false;
    tkb::ScheduleResult last_result;
    bool has_result = false;

    // Tu dong nap bo sample neu ton tai de nguoi dung thao tac nhanh
    if (fs::is_regular_file("05_TKB/sample/sessions.csv")) {
        auto loaded = tkb::loadProblemFromDirectory("05_TKB/sample");
        if (loaded.ok) {
            current_data = std::move(loaded.data);
            has_data = true;
        }
    }

    while (true) {
        printSeparator();
        std::cout << "CHUONG TRINH SAP XEP THOI KHOA BIEU - DE TAI 05 (05_TKB)\n";
        std::cout << "Bo du lieu hien tai: "
                  << (has_data ? (current_data.dataset_name + " (" +
                                  std::to_string(current_data.sessions.size()) + " buoi, " +
                                  std::to_string(current_data.rooms.size()) + " phong)")
                               : "(Chua nap)")
                  << "\n";
        printSeparator('-');
        std::cout << " 1. Chon / Nap bo du lieu moi (data_loader)\n";
        std::cout << " 2. Xem tong quan du lieu da chuan hoa & kiem tra dieu kien can\n";
        std::cout << " 3. Chay thuat toan Tham lam - Greedy (Tran Ngoc Tram)\n";
        std::cout << " 4. Chay thuat toan Quay lui - Backtracking (Nguyen Huy Quang)\n";
        std::cout << " 5. Chay thuat toan Cai tien - Improved (Phung Minh Hieu)\n";
        std::cout << " 6. Luong ket hop: Tham lam -> Neu ket thi chay Quay lui (Yeu cau c)\n";
        std::cout << " 7. Tra cuu & hien thi lich theo Lop / GV / Phong (Tran Ngoc Tram)\n";
        std::cout << " 8. Kiem chung tep lich CSV (vd: witness.csv) bang module validator\n";
        std::cout << " 9. Chay Benchmark so sanh 3 thuat toan (10, 20, 30, trap, custom)\n";
        std::cout << " 0. Thoat chuong trinh\n";
        printSeparator('-');
        std::cout << "Chon chuc nang (0-9): ";

        std::string line;
        if (!std::getline(std::cin, line)) {
            break;
        }
        int option = -1;
        if (!tkb::parseStrictInt(line, option)) {
            std::cout << "Vui long nhap so tu 0 den 9.\n";
            continue;
        }

        if (option == 0) {
            std::cout << "Tam biet!\n";
            break;
        }

        if (option == 1) {
            if (loadDatasetInteractive(current_data, has_data)) {
                has_result = false;
            }
            continue;
        }

        if (!has_data && option != 9) {
            std::cout << "Chua co bo du lieu nao duoc nap. Hay chon muc 1 truoc.\n";
            continue;
        }

        switch (option) {
            case 2:
                printDatasetSummary(current_data);
                break;

            case 3: {
                last_result = tkb::runGreedyScheduler(current_data);
                has_result = true;
                tkb::printScheduleOverview(current_data, last_result);
                if (!last_result.is_complete) {
                    printFailureDetails(current_data, last_result);
                }
                break;
            }

            case 4: {
                last_result = tkb::runBacktrackingScheduler(current_data);
                has_result = true;
                tkb::printScheduleOverview(current_data, last_result);
                if (!last_result.is_complete) {
                    printFailureDetails(current_data, last_result);
                }
                break;
            }

            case 5: {
                last_result = tkb::runImprovedScheduler(current_data);
                has_result = true;
                tkb::printScheduleOverview(current_data, last_result);
                if (!last_result.is_complete) {
                    printFailureDetails(current_data, last_result);
                }
                break;
            }

            case 6: {
                std::cout << "\n[Buoc 1] Chay thuat toan Tham lam (Greedy)...\n";
                auto greedy_res = tkb::runGreedyScheduler(current_data);
                tkb::printScheduleOverview(current_data, greedy_res);
                if (greedy_res.validation.is_valid_complete) {
                    std::cout << "-> Tham lam da tim duoc lich hop le hoan chinh!\n";
                    last_result = std::move(greedy_res);
                } else {
                    std::cout << "\n-> Tham lam bi ket (" << greedy_res.unscheduled_sessions.size()
                              << " buoi thieu). Khong ket luan vo nghiem voi Greedy!\n";
                    printFailureDetails(current_data, greedy_res);
                    std::cout << "\n[Buoc 2] Chuyen sang Quay lui (Backtracking) de kiem chung...\n";
                    auto bt_res = tkb::runBacktrackingScheduler(current_data);
                    tkb::printScheduleOverview(current_data, bt_res);
                    if (!bt_res.is_complete) {
                        printFailureDetails(current_data, bt_res);
                    }
                    last_result = std::move(bt_res);
                }
                has_result = true;
                break;
            }

            case 7: {
                if (!has_result) {
                    std::cout << "Chua co ket qua lap lich. Hay chay muc 3, 4, 5 hoac 6 truoc.\n";
                    break;
                }
                std::cout << "Tra cuu theo: 1-Lop | 2-Giang vien | 3-Phong: ";
                std::string sub;
                std::getline(std::cin, sub);
                std::cout << "Nhap ma can tra cuu (bo trong de in tat ca): ";
                std::string key;
                std::getline(std::cin, key);
                key = tkb::trimWhitespace(key);

                if (sub == "1") {
                    tkb::printScheduleByClass(current_data, last_result.schedule, key);
                } else if (sub == "2") {
                    tkb::printScheduleByTeacher(current_data, last_result.schedule, key);
                } else if (sub == "3") {
                    tkb::printScheduleByRoom(current_data, last_result.schedule, key);
                } else {
                    std::cout << "Lua chon tra cuu khong hop le.\n";
                }
                break;
            }

            case 8: {
                fs::path default_witness = fs::path(current_data.dataset_dir) / "witness.csv";
                std::cout << "Nhap duong dan tep lich CSV";
                if (fs::is_regular_file(default_witness)) {
                    std::cout << " [Enter de dung: " << default_witness.string() << "]";
                }
                std::cout << ": ";
                std::string csv_path;
                std::getline(std::cin, csv_path);
                csv_path = tkb::trimWhitespace(csv_path);
                if (csv_path.empty() && fs::is_regular_file(default_witness)) {
                    csv_path = default_witness.string();
                }

                auto sch_file = tkb::loadScheduleFromCsv(csv_path);
                if (!sch_file.ok) {
                    for (const auto& e : sch_file.errors) {
                        std::cout << "  x " << e << "\n";
                    }
                    break;
                }
                auto report = tkb::validateSchedule(current_data, sch_file.schedule);
                printValidationReportDetails(report, csv_path);

                if (has_result && last_result.validation.is_valid_complete) {
                    auto cmp = tkb::compareWithWitness(
                        current_data, last_result.schedule, sch_file.schedule);
                    std::cout << "Doi chieu voi ket qua vua chay:\n"
                              << "  - Trung khop hoan toan : " << (cmp.exact_match ? "CO" : "KHONG") << "\n"
                              << "  - So buoi giong nhau   : " << cmp.matching_assignments
                              << "/" << current_data.sessions.size() << "\n"
                              << "  - Duoc chap nhan       : "
                              << (cmp.accepted ? "CO (hop le du rang buoc)" : "KHONG") << "\n";
                }
                break;
            }

            case 9: {
                std::vector<std::string> bench_dirs = {
                    "05_TKB/10",
                    "05_TKB/20",
                    "05_TKB/30",
                    "05_TKB/trap",
                    "tests/custom_tests/multi_trap",
                    "tests/custom_tests/late_constraint"
                };
                auto rows = tkb::runBenchmarkSuite(bench_dirs, 20);
                tkb::printBenchmarkTable(rows);
                break;
            }

            default:
                std::cout << "Lua chon khong hop le (0-9).\n";
                break;
        }
    }

    return 0;
}
