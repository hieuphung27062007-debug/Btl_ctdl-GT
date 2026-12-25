# Chuẩn Giao Tiếp Dữ Liệu & Module Dùng Chung (Giai đoạn 1)

- **Đề tài**: `05_TKB` — Sắp xếp Thời khóa biểu (Thứ Hai – Thứ Sáu, 4 ca/ngày)
- **Ngôn ngữ thống nhất**: **C++17** *(bắt buộc theo `De_BTL_CTDL_GT.pdf` trang 1: "Mỗi nhóm chọn một đề tài và xây dựng chương trình bằng C++")*
- **Người biên soạn**: Lê Gia Khánh (`a48572`) — Trưởng nhóm & Dữ liệu / Ràng buộc
- **Đối tượng áp dụng**: Toàn bộ 4 thành viên (`Lê Gia Khánh`, `Trần Ngọc Trâm`, `Nguyễn Huy Quang`, `Phùng Minh Hiếu`)

> Tài liệu này khóa cứng các cấu trúc dữ liệu và chữ ký hàm dùng chung để cả 4 thành viên có thể lập trình **song song** trên các nhánh Git riêng mà không xung đột khi ghép nối (integration).

---

## 1. Quy ước miền dữ liệu chuẩn hóa (`include/models.h`)

- **Ngày học (`day`)**: số nguyên trong `[2, 6]` (Thứ 2 = `2`, ..., Thứ 6 = `6`).
- **Ca học (`slot`)**: số nguyên trong `[1, 4]` (Ca 1 = `1`, ..., Ca 4 = `4`).
- **Chỉ số ca phẳng (`time_idx`)**: ánh xạ 1-1 `(day, slot) <-> [0..19]` bằng:
  - `tkb::toTimeIndex(day, slot)` -> `(day - 2) * 4 + (slot - 1)`
  - `tkb::fromTimeIndex(time_idx)` -> `{day, slot}`
- **Tách riêng buổi cùng môn**: khóa định danh duy nhất của mỗi buổi là `Session::id` (ví dụ `B1`, `B8` đều có `subject = M0` nhưng là 2 phần tử hoàn toàn riêng biệt trong `ProblemData::sessions`).
- **Tệp `witness.csv`**: **TUYỆT ĐỐI KHÔNG** dùng làm đầu vào cho thuật toán lập lịch. Chỉ dùng qua `loadScheduleFromCsv()` + `compareWithWitness()` để đối chiếu sau khi đã chạy xong.

### Các cấu trúc cốt lõi

| Struct | Mục đích | Các trường chính |
| :--- | :--- | :--- |
| `Session` | Một buổi học cần xếp | `id`, `subject`, `class_name`, `teacher`, `size`, kèm chỉ số nguyên hóa `session_idx`, `class_idx`, `teacher_idx`, `subject_idx` |
| `Room` | Một phòng học | `id`, `capacity`, `room_idx` |
| `BusySlot` | Một ca bận của GV | `teacher`, `day`, `slot` |
| `Assignment` | Một dòng xếp lịch | `session_id`, `day`, `slot`, `room_id` |
| `Schedule` | Tập hợp các `Assignment` | `assignments`, helper `findBySessionId()` |
| `ProblemData` | Toàn bộ dữ liệu đã chuẩn hóa | `sessions`, `rooms`, `busy_list`, `classes`, `teachers`, `subjects`, `teacher_busy[t_idx][0..19]`, `suitable_rooms[s_idx]`, `suitable_rooms_by_capacity[s_idx]` |
| `ScheduleResult` | Kết quả chuẩn hóa cho 3 thuật toán | `algorithm_name`, `schedule`, `is_complete`, `is_valid`, `proved_infeasible`, `unscheduled_sessions`, `obstacles`, `conflict_count`, `backtrack_count`, `nodes_visited`, `elapsed_ms`, `validation` |

---

## 2. Cách sử dụng bộ kiểm tra ràng buộc dùng chung (`include/validator.h`)

### 2.1. Trong quá trình chạy thuật toán — dùng `tkb::ScheduleState` (độ phức tạp $O(1)$)

Thay vì tự viết lại các mảng đánh dấu phòng/lớp/GV, cả 3 thuật toán **Tham lam**, **Quay lui**, **Cải tiến** đều sử dụng chung `tkb::ScheduleState`:

```cpp
tkb::ScheduleState state(data);

// Kiểm tra O(1) có xếp được buổi s_idx vào ca time_idx (0..19), phòng r_idx không:
if (state.canAssignByTimeIndex(s_idx, time_idx, r_idx)) {
    state.assignByTimeIndex(s_idx, time_idx, r_idx);  // O(1)
    // ... nếu là Backtracking và nhánh con thất bại:
    state.unassign(s_idx);                            // O(1) hoàn tác
}

// Xuất lịch cuối cùng:
result.schedule = state.toSchedule();
```

Các tiện ích có sẵn cho **Heuristic (Cải tiến)** và **Phân tích xung đột**:
- `state.countAvailablePlacements(s_idx)`: đếm số cặp `(ca, phòng)` hợp lệ còn lại của buổi `s_idx` -> dùng trực tiếp cho **MRV (Minimum Remaining Values)** và **Forward Checking**!
- `data.suitable_rooms_by_capacity[s_idx]`: danh sách phòng đủ sức chứa cho `s_idx`, đã sắp xếp tăng dần theo sức chứa -> dùng trực tiếp cho **Best-Fit Room**!
- `state.diagnoseSession(s_idx)`: trả về `ObstacleAnalysis` chỉ rõ tài nguyên (phòng/lớp/GV) và buổi học nào đang chặn `s_idx`.
- `tkb::checkNecessaryConditions(data)`: kiểm tra nhanh các điều kiện cần (phát hiện tức thì `small_room`, `no_slot`, `same_class`).

### 2.2. Bắt buộc trước khi trả kết quả — Quy ước nhất quán

Mọi hàm lập lịch (`runGreedyScheduler`, `runBacktrackingScheduler`, `runImprovedScheduler`) **PHẢI** gọi dòng sau ngay trước khi `return result;`:

```cpp
tkb::finalizeAndValidateResult(data, result);
```

Hàm này sẽ tự động:
1. Gọi `tkb::validateSchedule(data, result.schedule)` kiểm tra độc lập toàn bộ 9 ràng buộc cứng.
2. Cập nhật chính xác `result.validation`, `result.is_valid`, `result.is_complete`, `result.unscheduled_sessions`.
3. Nếu lịch chưa hoàn chỉnh, tự động chạy `diagnoseUnscheduledSessions()` để điền `result.obstacles` cho báo cáo trở ngại.

### 2.3. Quy tắc đo thời gian chạy

Theo `Dataset_BTL/README.txt`:
> *"Không tính thời gian đọc tệp và in kết quả."*

Do đó:
- Chỉ đo bằng `std::chrono::steady_clock` bọc quanh phần lõi thuật toán (không đặt `std::cout` bên trong vùng đo).
- Lưu kết quả vào `result.elapsed_ms` theo đơn vị **mili-giây (ms)**.

---

## 3. Phân định file sở hữu của từng thành viên (tránh merge conflict)

| Thành viên | File được phép chỉnh sửa trực tiếp | File chỉ đọc (muốn đổi cần tạo Issue/nhắn nhóm) |
| :--- | :--- | :--- |
| **Lê Gia Khánh (`a48572`)** | `include/models.h`, `src/models.cpp`, `include/data_loader.h`, `src/data_loader.cpp`, `include/validator.h`, `src/validator.cpp`, `src/main.cpp`, `tests/test_loader_validator.cpp` | Các file của thành viên khác (chỉ review qua PR) |
| **Trần Ngọc Trâm (`A52868`)** | `src/greedy_scheduler.cpp`, `src/display_and_report.cpp` (và bổ sung test riêng nếu cần) | `include/models.h`, `include/data_loader.h`, `include/validator.h` |
| **Nguyễn Huy Quang (`A53000`)** | `src/backtracking_scheduler.cpp` (và thêm `tests/test_backtracking.cpp`) | `include/models.h`, `include/data_loader.h`, `include/validator.h` |
| **Phùng Minh Hiếu (`A53123`)** | `src/improved_scheduler.cpp`, `src/benchmark.cpp` (và script vẽ biểu đồ trong `scripts/`) | `include/models.h`, `include/data_loader.h`, `include/validator.h` |

---

## 4. Checklist bàn giao cho từng bạn theo lộ trình

- **Trần Ngọc Trâm (`A52868`)**:
  - [ ] Cài đặt `runGreedyScheduler(const ProblemData& data)` trong `src/greedy_scheduler.cpp`.
  - [ ] Đảm bảo trên `05_TKB/trap`, Greedy chọn `B1` vào `(Thứ 2, Ca 1, P1)` sẽ làm kẹt `B2`, liệt kê rõ `B2` thiếu và lý do xung đột (không kết luận vô nghiệm!).
  - [ ] Cài đặt hiển thị/tra cứu đủ ngày, ca, mã buổi theo Lớp / Giảng viên / Phòng trong `src/display_and_report.cpp`.
- **Nguyễn Huy Quang (`A53000`)**:
  - [ ] Cài đặt `runBacktrackingScheduler(const ProblemData& data, long long max_nodes)` bằng **C++17** trong `src/backtracking_scheduler.cpp` (thay cho bản nháp Python `.py` trước đó).
  - [ ] Tìm được lịch hoàn chỉnh trên `sample`, `trap`, `10`, `20`, `30`, `tests/custom_tests/same_subject_diff_id`, `tests/custom_tests/multi_trap`.
  - [ ] Đối chiếu với `witness.csv` bằng `compareWithWitness()` và chứng minh vô nghiệm (`proved_infeasible = true`) trên `no_slot`, `small_room`, `same_class`.
- **Phùng Minh Hiếu (`A53123`)**:
  - [ ] Cài đặt `runImprovedScheduler(const ProblemData& data, const ImprovedOptions& options)` với heuristic (MRV + Best-Fit Room + Forward Checking + Precheck).
  - [ ] Hoàn thiện `runBenchmarkOnDataset()` (lặp nhiều lần để lấy thời gian ổn định) và `printBenchmarkTable()` / `exportBenchmarkCsv()`.
  - [ ] Chạy thực nghiệm so sánh 3 thuật toán trên bộ `10`, `20`, `30` + `trap` + `multi_trap` + ca vô nghiệm, phân tích cả trường hợp cải tiến có ích và chưa có ích.
