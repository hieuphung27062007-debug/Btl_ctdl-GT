# Đề tài 05 (`05_TKB`): Chương trình Sắp Xếp Thời Khóa Biểu (C++17)

Bài tập lớn cuối kỳ môn **Cấu trúc dữ liệu và Giải thuật** — Trường Đại học Thăng Long, Khoa Công nghệ Thông tin.

Chương trình lập lịch học từ **Thứ Hai đến Thứ Sáu** (`day = 2..6`), mỗi ngày **4 ca** (`slot = 1..4`, tổng 20 ca/tuần), đảm bảo đầy đủ các ràng buộc cứng về sức chứa phòng, lịch bận giảng viên và không trùng phòng/lớp/giảng viên trong cùng ca; đồng thời hỗ trợ so sánh 3 phiên bản thuật toán (**Tham lam**, **Quay lui**, **Cải tiến**) trên dữ liệu chuẩn và dữ liệu mới.

---

## 1. Phân công thành viên nhóm

| Thành viên | Mã SV | Vai trò chính | Module / Sản phẩm bàn giao |
| :--- | :--- | :--- | :--- |
| **Lê Gia Khánh** | `a48572` | **Trưởng nhóm & Dữ liệu / Ràng buộc** | `models`, `data_loader`, `validator`, `main.cpp`, kiểm thử nền tảng, tích hợp & tổng hợp báo cáo |
| **Trần Ngọc Trâm** | `A52868` | Thuật toán Tham lam & Tra cứu | `greedy_scheduler`, `display_and_report`, phần báo cáo Tham lam & xung đột |
| **Nguyễn Huy Quang** | `A53000` | Thuật toán Quay lui & Kiểm chứng | `backtracking_scheduler`, kiểm chứng `witness.csv`, phân tích vô nghiệm |
| **Phùng Minh Hiếu** | `A53123` | Đánh giá Thực nghiệm & Cải tiến | `improved_scheduler`, `benchmark`, bảng số liệu/biểu đồ so sánh 10/20/30 buổi |

---

## 2. Cấu trúc thư mục dự án

```text
Btl_ctdl-GT/
├── 05_TKB/                      # Bộ dữ liệu chuẩn từ Dataset_BTL.zip (sample, trap, 10, 20, 30, no_slot, small_room, same_class)
├── Bảng Phân Công Công Việc - Đề Tài 05 (05_TKB).pdf
├── include/
│   ├── models.h                 # [Khánh] Cấu trúc dữ liệu chung (Session, Room, BusySlot, Schedule, ...)
│   ├── data_loader.h            # [Khánh] Đọc & chuẩn hóa CSV (sessions, rooms, busy, witness)
│   ├── validator.h              # [Khánh] ScheduleState O(1) & kiểm tra toàn bộ ràng buộc dùng chung
│   ├── greedy_scheduler.h       # [Trâm]  Giao diện thuật toán Tham lam
│   ├── display_and_report.h     # [Trâm]  Giao diện hiển thị & tra cứu theo Lớp/GV/Phòng
│   ├── backtracking_scheduler.h # [Quang] Giao diện thuật toán Quay lui
│   ├── improved_scheduler.h     # [Hiếu]  Giao diện phiên bản Cải tiến (Heuristic)
│   └── benchmark.h              # [Hiếu]  Giao diện đo lường thực nghiệm & xuất CSV
├── src/
│   ├── models.cpp               # [Khánh] Đã hoàn thiện
│   ├── data_loader.cpp          # [Khánh] Đã hoàn thiện
│   ├── validator.cpp            # [Khánh] Đã hoàn thiện
│   ├── main.cpp                 # [Khánh] Khung chương trình chính (Menu + CLI)
│   ├── greedy_scheduler.cpp     # [Trâm]  Stub sẵn sàng code
│   ├── display_and_report.cpp   # [Trâm]  Stub sẵn sàng code
│   ├── backtracking_scheduler.cpp # [Quang] Stub sẵn sàng code
│   ├── improved_scheduler.cpp   # [Hiếu]  Stub sẵn sàng code
│   └── benchmark.cpp            # [Hiếu]  Stub sẵn sàng code
├── tests/
│   ├── test_loader_validator.cpp # [Khánh] Bộ test tự động (65 test cases) cho data_loader & validator
│   └── custom_tests/            # Bộ test nhóm tự xây dựng (same_subject_diff_id, multi_trap, invalid_data)
├── docs/
│   ├── INTERFACE_SPEC.md        # Chuẩn giao tiếp Giai đoạn 1 cho 4 thành viên
│   ├── GIT_WORKFLOW.md          # Quy trình GitHub (Issue, Branch, PR, Review)
│   └── REPORT_OUTLINE.md        # Đề cương báo cáo 5 chương & bản thảo Chương 1-2
├── build.ps1                    # Script biên dịch nhanh trên Windows (PowerShell)
├── Makefile                     # Biên dịch bằng make (Linux/macOS/MSYS2)
└── CMakeLists.txt               # Cấu hình CMake (VS Code / CLion)
```

---

## 3. Hướng dẫn biên dịch

Yêu cầu trình biên dịch hỗ trợ **C++17** (`g++ >= 9` hoặc `clang++` hoặc MSVC).

### Cách 1: Windows (PowerShell + MinGW/MSYS2 `g++`)
```powershell
# Biên dịch chương trình chính và bộ kiểm thử
.\build.ps1

# Biên dịch và chạy ngay bộ kiểm thử tự động
.\build.ps1 -RunTests
```

### Cách 2: Biên dịch trực tiếp bằng `g++`
```bash
mkdir -p build
g++ -std=c++17 -O2 -Wall -Wextra -Iinclude \
    src/models.cpp src/data_loader.cpp src/validator.cpp \
    src/greedy_scheduler.cpp src/display_and_report.cpp \
    src/backtracking_scheduler.cpp src/improved_scheduler.cpp \
    src/benchmark.cpp src/main.cpp \
    -o build/tkb_app
```

Biên dịch bộ kiểm thử cho `data_loader` & `validator`:
```bash
g++ -std=c++17 -O2 -Wall -Wextra -Iinclude \
    src/models.cpp src/data_loader.cpp src/validator.cpp \
    tests/test_loader_validator.cpp \
    -o build/test_loader_validator
```

### Cách 3: Dùng `Makefile` hoặc `CMake`
```bash
make all      # Biên dịch app và chạy test
make run      # Chạy chương trình chính
```
Hoặc:
```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

---

## 4. Cách chạy và ví dụ

### 4.1. Chế độ menu tương tác (mặc định)
```bash
./build/tkb_app
```
Menu cho phép chọn bộ dữ liệu chuẩn (`05_TKB/*`), bộ dữ liệu tự xây dựng (`tests/custom_tests/*`), hoặc **nhập đường dẫn tới bất kỳ thư mục dữ liệu mới nào** chứa `sessions.csv`, `rooms.csv`, `busy.csv`.

### 4.2. Chế độ dòng lệnh (CLI)
1. **Đọc, chuẩn hóa và phân tích một bộ dữ liệu:**
   ```bash
   ./build/tkb_app --inspect 05_TKB/10
   ./build/tkb_app --inspect 05_TKB/same_class
   ```
2. **Kiểm chứng một tệp lịch CSV (ví dụ `witness.csv`) bằng module `validator`:**
   ```bash
   ./build/tkb_app --validate 05_TKB/trap 05_TKB/trap/witness.csv
   ```
3. **Kiểm tra hàng loạt toàn bộ các bộ dữ liệu và đối chiếu `witness.csv`:**
   ```bash
   ./build/tkb_app --check-all 05_TKB
   ```
4. **Chạy bộ kiểm thử tự động (Unit & Integration Tests):**
   ```bash
   ./build/test_loader_validator
   ```

---

## 5. Tài liệu dành cho thành viên nhóm

- Đọc [docs/INTERFACE_SPEC.md](docs/INTERFACE_SPEC.md) trước khi bắt đầu code để nắm rõ cấu trúc dữ liệu `ProblemData`, `ScheduleState`, `ScheduleResult` và quy ước gọi `validator`.
- Đọc [docs/GIT_WORKFLOW.md](docs/GIT_WORKFLOW.md) để tạo branch, commit và mở Pull Request đúng quy chuẩn chấm điểm GitHub.
- Đọc [docs/REPORT_OUTLINE.md](docs/REPORT_OUTLINE.md) để chuẩn bị nội dung báo cáo 5 chương theo phần việc của từng thành viên.
