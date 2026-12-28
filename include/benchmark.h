// ######## [HIEU] PHAN PHU TRACH: Phung Minh Hieu (A53123) - Cai tien, so sanh thuc nghiem ########
#ifndef TKB_BENCHMARK_H
#define TKB_BENCHMARK_H

#include "models.h"

#include <string>
#include <vector>

namespace tkb {

// ============================================================================
// MODULE: benchmark
// Phu trach: Phung Minh Hieu (Ma SV: A53123)
// Yeu cau (d):
//  - Chay thuc nghiem so sanh so buoi xep duoc, so xung dot, so lan quay lui,
//    thoi gian chay tren cac bo 10, 20, 30 buoi (va cac ca bien/trap/vo nghiem).
//  - Xuat bang so lieu & tep CSV de ve bieu do so sanh trong bao cao Chuong 4.
// ============================================================================

struct BenchmarkRow {
    std::string dataset_name;
    int total_sessions = 0;
    ScheduleResult greedy;
    ScheduleResult backtracking;
    ScheduleResult improved;
};

BenchmarkRow runBenchmarkOnDataset(const ProblemData& data, int repeat_runs = 1);

std::vector<BenchmarkRow> runBenchmarkSuite(
    const std::vector<std::string>& dataset_dirs,
    int repeat_runs = 1);

void printBenchmarkTable(const std::vector<BenchmarkRow>& rows);

bool exportBenchmarkCsv(
    const std::string& csv_path,
    const std::vector<BenchmarkRow>& rows);

}  // namespace tkb

#endif  // TKB_BENCHMARK_H
