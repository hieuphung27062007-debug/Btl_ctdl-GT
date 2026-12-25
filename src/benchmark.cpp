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
    // TODO [Phung Minh Hieu - A53123]:
    // Co the cai tien lay trung binh thoi gian qua repeat_runs lan chay (khong tinh I/O)
    // de giam nhieu do luong khi thoi gian chay rat nho (< 1 ms).
    if (repeat_runs < 1) {
        repeat_runs = 1;
    }

    BenchmarkRow row;
    row.dataset_name = data.dataset_name;
    row.total_sessions = static_cast<int>(data.sessions.size());
    row.greedy = runGreedyScheduler(data);
    row.backtracking = runBacktrackingScheduler(data);
    row.improved = runImprovedScheduler(data);
    return row;
}

std::vector<BenchmarkRow> runBenchmarkSuite(
    const std::vector<std::string>& dataset_dirs,
    int repeat_runs) {
    std::vector<BenchmarkRow> rows;
    for (const auto& dir : dataset_dirs) {
        LoadResult loaded = loadProblemFromDirectory(dir);
        if (!loaded.ok) {
            std::cerr << "[Benchmark] Bo qua thu muc loi: " << dir << "\n";
            continue;
        }
        rows.push_back(runBenchmarkOnDataset(loaded.data, repeat_runs));
    }
    return rows;
}

void printBenchmarkTable(const std::vector<BenchmarkRow>& rows) {
    // TODO [Phung Minh Hieu - A53123]: Trinh bay bang so sanh chi tiet hon cho bao cao.
    std::cout << "\n================ BANG SO SANH THUC NGHIEM (BENCHMARK) ================\n";
    std::cout << std::left << std::setw(14) << "Dataset"
              << std::setw(18) << "Thuat toan"
              << std::setw(10) << "Da xep"
              << std::setw(10) << "Hop le"
              << std::setw(12) << "Xung dot"
              << std::setw(12) << "Quay lui"
              << std::setw(12) << "Time (ms)" << "\n";
    std::cout << std::string(88, '-') << "\n";

    auto printRow = [](const std::string& ds, const ScheduleResult& r) {
        std::cout << std::left << std::setw(14) << ds
                  << std::setw(18) << r.algorithm_name.substr(0, 16)
                  << std::setw(10)
                  << (std::to_string(r.validation.scheduled_unique_count) + "/" +
                      std::to_string(r.validation.total_sessions))
                  << std::setw(10) << (r.validation.is_valid_complete ? "OK" : "CHUA DU")
                  << std::setw(12) << r.conflict_count
                  << std::setw(12) << r.backtrack_count
                  << std::fixed << std::setprecision(4) << r.elapsed_ms << "\n";
    };

    for (const auto& row : rows) {
        printRow(row.dataset_name, row.greedy);
        printRow(row.dataset_name, row.backtracking);
        printRow(row.dataset_name, row.improved);
        std::cout << std::string(88, '-') << "\n";
    }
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
    auto writeOne = [&](const std::string& ds, const ScheduleResult& r) {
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
    };
    for (const auto& row : rows) {
        writeOne(row.dataset_name, row.greedy);
        writeOne(row.dataset_name, row.backtracking);
        writeOne(row.dataset_name, row.improved);
    }
    return out.good();
}

}  // namespace tkb
