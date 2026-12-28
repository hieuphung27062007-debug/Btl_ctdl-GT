// ######## [HIEU] PHAN PHU TRACH: Phung Minh Hieu (A53123) - Cai tien, so sanh thuc nghiem ########
// ============================================================================
// Module Benchmark - Phung Minh Hieu (A53123)
// ============================================================================
#include "benchmark.h"
#include "backtracking_scheduler.h"
#include "data_loader.h"
#include "greedy_scheduler.h"
#include "improved_scheduler.h"

#include <fstream>
#include <iomanip>
#include <iostream>

namespace tkb {

BenchmarkRow runBenchmarkOnDataset(const ProblemData& data, int repeat_runs) {
    if (repeat_runs < 1) {
        repeat_runs = 1;
    }
    // Neu truyen vao 1 thi chay 5 lan lay trung binh cho do nhieu
    int so_lan = (repeat_runs == 1) ? 5 : repeat_runs;

    BenchmarkRow row;
    row.dataset_name = data.dataset_name;
    row.total_sessions = (int)data.sessions.size();

    // 1. Chay va tinh thoi gian trung binh cho Greedy
    double tong_greedy = 0;
    for (int i = 0; i < so_lan; i++) {
        row.greedy = runGreedyScheduler(data);
        tong_greedy += row.greedy.elapsed_ms;
    }
    row.greedy.elapsed_ms = tong_greedy / so_lan;

    // 2. Chay va tinh thoi gian trung binh cho Backtracking
    double tong_bt = 0;
    for (int i = 0; i < so_lan; i++) {
        row.backtracking = runBacktrackingScheduler(data);
        tong_bt += row.backtracking.elapsed_ms;
    }
    row.backtracking.elapsed_ms = tong_bt / so_lan;

    // 3. Chay va tinh thoi gian trung binh cho Improved
    double tong_imp = 0;
    for (int i = 0; i < so_lan; i++) {
        row.improved = runImprovedScheduler(data);
        tong_imp += row.improved.elapsed_ms;
    }
    row.improved.elapsed_ms = tong_imp / so_lan;

    return row;
}

std::vector<BenchmarkRow> runBenchmarkSuite(
    const std::vector<std::string>& dataset_dirs,
    int repeat_runs) {

    std::vector<BenchmarkRow> rows;
    for (int i = 0; i < (int)dataset_dirs.size(); i++) {
        LoadResult loaded = loadProblemFromDirectory(dataset_dirs[i]);
        if (!loaded.ok) {
            std::cerr << "[Benchmark] Bo qua thu muc loi: " << dataset_dirs[i] << "\n";
            continue;
        }
        rows.push_back(runBenchmarkOnDataset(loaded.data, repeat_runs));
    }

    // Tu dong luu ket qua ra file CSV de ve bieu do
    if (!rows.empty()) {
        if (exportBenchmarkCsv("benchmark_results.csv", rows)) {
            std::cout << "[Benchmark] Da luu ket qua ra file 'benchmark_results.csv'\n";
        }
    }
    return rows;
}

static void inMotDong(const std::string& ds, const ScheduleResult& r) {
    std::string da_xep = std::to_string(r.validation.scheduled_unique_count) + "/" +
                         std::to_string(r.validation.total_sessions);
    std::string hop_le = r.validation.is_valid_complete ? "OK" : "CHUA DU";

    std::cout << std::left << std::setw(18) << ds
              << std::setw(25) << r.algorithm_name.substr(0, 24)
              << std::setw(10) << da_xep
              << std::setw(10) << hop_le
              << std::setw(12) << r.conflict_count
              << std::setw(12) << r.backtrack_count
              << std::fixed << std::setprecision(4) << r.elapsed_ms << "\n";
}

void printBenchmarkTable(const std::vector<BenchmarkRow>& rows) {
    std::cout << "\n===================== BANG SO SANH THUC NGHIEM (BENCHMARK) =====================\n";
    std::cout << std::left << std::setw(18) << "Dataset"
              << std::setw(25) << "Thuat toan"
              << std::setw(10) << "Da xep"
              << std::setw(10) << "Hop le"
              << std::setw(12) << "Xung dot"
              << std::setw(12) << "Quay lui"
              << std::setw(12) << "Time (ms)" << "\n";
    std::cout << std::string(99, '-') << "\n";

    for (int i = 0; i < (int)rows.size(); i++) {
        inMotDong(rows[i].dataset_name, rows[i].greedy);
        inMotDong(rows[i].dataset_name, rows[i].backtracking);
        inMotDong(rows[i].dataset_name, rows[i].improved);
        std::cout << std::string(99, '-') << "\n";
    }
}

static void ghiMotDongCsv(std::ofstream& out, const std::string& ds, const ScheduleResult& r) {
    out << ds << ',' << r.algorithm_name << ','
        << r.validation.scheduled_unique_count << ','
        << r.validation.total_sessions << ','
        << (r.validation.is_valid_partial ? 1 : 0) << ','
        << (r.validation.is_complete ? 1 : 0) << ','
        << (r.validation.is_valid_complete ? 1 : 0) << ','
        << (r.proved_infeasible ? 1 : 0) << ','
        << r.conflict_count << ','
        << r.backtrack_count << ','
        << r.nodes_visited << ','
        << std::fixed << std::setprecision(6) << r.elapsed_ms << '\n';
}

bool exportBenchmarkCsv(
    const std::string& csv_path,
    const std::vector<BenchmarkRow>& rows) {
    std::ofstream out(csv_path);
    if (!out.is_open()) {
        return false;
    }
    out << "dataset,algorithm,scheduled,total,valid_partial,complete,valid_complete,"
           "proved_infeasible,conflicts,backtracks,nodes_visited,elapsed_ms\n";

    for (int i = 0; i < (int)rows.size(); i++) {
        ghiMotDongCsv(out, rows[i].dataset_name, rows[i].greedy);
        ghiMotDongCsv(out, rows[i].dataset_name, rows[i].backtracking);
        ghiMotDongCsv(out, rows[i].dataset_name, rows[i].improved);
    }
    return out.good();
}

}  // namespace tkb
