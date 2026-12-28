# BTL Cấu trúc dữ liệu & Giải thuật — Đề tài 05: Sắp xếp thời khóa biểu (`05_TKB`)

Dự án C++17 xếp các buổi học vào ca (Thứ 2 – Thứ 6, 4 ca/ngày) và phòng, cài đặt và so sánh 3 thuật toán:

- **Tham lam**: theo thứ tự buổi trong tệp, lấy chỗ hợp lệ đầu tiên, không sửa lại.
- **Quay lui**: gỡ và thử lại khi bị tắc; chỉ kết luận vô nghiệm khi đã duyệt hết hoặc có buổi không có chỗ nào ngay từ đầu.
- **Cải tiến**: kiểm tra điều kiện cần, chọn buổi ít lựa chọn nhất (MRV), forward checking, ưu tiên phòng nhỏ nhất đủ chỗ.

Ràng buộc: phòng đủ chỗ; giảng viên không bận; trong cùng một ca không trùng phòng, lớp hoặc giảng viên; mỗi buổi xuất hiện đúng một lần.

## 1. Cấu trúc thư mục

```text
.
├── include/                        # Khai báo (.h)
├── src/
│   ├── main.cpp                    # [Khánh] Menu và tham số dòng lệnh
│   ├── models.cpp                  # [Khánh] Cấu trúc dữ liệu
│   ├── data_loader.cpp             # [Khánh] Đọc và chuẩn hóa CSV
│   ├── validator.cpp               # [Khánh] Kiểm tra ràng buộc
│   ├── greedy_scheduler.cpp        # [Trâm]  Tham lam
│   ├── display_and_report.cpp      # [Trâm]  Tra cứu, hiển thị
│   ├── backtracking_scheduler.cpp  # [Quang] Quay lui
│   ├── improved_scheduler.cpp      # [Hiếu]  Cải tiến
│   └── benchmark.cpp               # [Hiếu]  So sánh thực nghiệm
├── tests/
│   ├── test_loader_validator.cpp   # [Khánh]
│   ├── test_greedy.cpp             # [Trâm]
│   ├── test_backtracking.cpp       # [Quang]
│   ├── test_improved.cpp           # [Hiếu]
│   └── custom_tests/               # Dữ liệu nhóm tự xây dựng
├── 05_TKB/                         # Dữ liệu đề bài
├── quay_lui/                       # Bản quay lui chạy độc lập
├── docs/                           # Tài liệu nhóm
├── Makefile
└── README.md
```

## 2. Phân công

| Thành viên | Nhánh làm việc | Vai trò chính | File phụ trách |
|---|---|---|---|
| Lê Gia Khánh (A48572) | `feat/main-docs` | Trưởng nhóm, dữ liệu & ràng buộc | `main`, `models`, `data_loader`, `validator`, `test_loader_validator`, `build.ps1`, `Makefile`, `CMakeLists.txt`, `README.md` |
| Trần Ngọc Trâm (A52868) | `feat/greedy` | Thuật toán Tham lam & Tra cứu | `greedy_scheduler`, `display_and_report`, `test_greedy` |
| Nguyễn Huy Quang (A53000) | `feat/backtracking-tags` | Thuật toán Quay lui & Kiểm chứng | `backtracking_scheduler`, `test_backtracking`, `quay_lui/` |
| Phùng Minh Hiếu (A53123) | `feat/improved` | Cải tiến & Đánh giá thực nghiệm | `improved_scheduler`, `benchmark`, `test_improved`, `late_constraint/` |

## 3. Biên dịch và chạy

Chạy mọi lệnh từ thư mục gốc.

### Windows (PowerShell, g++ 9 trở lên)

Cách nhanh nhất (biên dịch chương trình và chạy đủ 4 bộ kiểm thử):
```powershell
.\build.ps1 -RunTests
.\build\tkb_app.exe
```

Hoặc biên dịch thủ công bằng `g++`:
```powershell
mkdir build -Force
g++ -std=c++17 -O2 -static -Iinclude src/*.cpp -o build/tkb_app.exe
.\build\tkb_app.exe

# Kiểm thử (tổng 128 ca: 65 + 10 + 43 + 10)
$c = "src/models.cpp","src/data_loader.cpp","src/validator.cpp"
g++ -std=c++17 -O2 -static -Iinclude $c tests/test_loader_validator.cpp -o build/test_loader.exe
g++ -std=c++17 -O2 -static -Iinclude $c src/greedy_scheduler.cpp tests/test_greedy.cpp -o build/test_greedy.exe
g++ -std=c++17 -O2 -static -Iinclude $c src/backtracking_scheduler.cpp tests/test_backtracking.cpp -o build/test_backtracking.exe
g++ -std=c++17 -O2 -static -Iinclude $c src/improved_scheduler.cpp tests/test_improved.cpp -o build/test_improved.exe
.\build\test_loader.exe; .\build\test_greedy.exe; .\build\test_backtracking.exe; .\build\test_improved.exe
```

### Linux / macOS / MSYS2

```bash
make app            # build/tkb_app
make test           # toàn bộ kiểm thử
make test_greedy    # chỉ tham lam
make test_improved  # chỉ cải tiến
```

### Tham số dòng lệnh

```bash
./build/tkb_app                                    # Menu tương tác
./build/tkb_app --algo greedy 05_TKB/trap          # greedy | backtracking | improved
./build/tkb_app --inspect 05_TKB/30                # Xem dữ liệu, kiểm tra điều kiện cần
./build/tkb_app --validate 05_TKB/trap 05_TKB/trap/witness.csv
./build/tkb_app --check-all 05_TKB
./build/tkb_app --help
```

Mã thoát của `--algo`: `0` xếp đủ và hợp lệ, `1` sai tham số hoặc dữ liệu, `2` chưa xếp đủ, `3` đã chứng minh vô nghiệm.

## 4. Dữ liệu

| Tệp | Cột |
|---|---|
| `sessions.csv` | `id,subject,class,teacher,size` |
| `rooms.csv` | `room,capacity` |
| `busy.csv` | `teacher,day,slot` (ngày 2–6, ca 1–4) |

Bộ nhóm tự xây dựng trong `tests/custom_tests/`:

| Bộ | Kiểm tra điều gì |
|---|---|
| `same_subject_diff_id` | Cùng môn, khác mã phải xếp riêng |
| `multi_trap` | Tham lam kẹt ở nhiều buổi |
| `late_constraint` | Buổi bị ràng buộc chặt nằm cuối tệp |
| `invalid_data` | Dữ liệu lỗi phải bị từ chối |

## 5. Kết quả so sánh

Mục `9` trong menu chạy trung bình 20 lần (không tính đọc tệp) và lưu `benchmark_results.csv`. Thứ tự số liệu: tham lam / quay lui / cải tiến.

| Bộ | Số buổi xếp được | Xung đột | Quay lui |
|---|---|---|---|
| 10 | 10 / 10 / 10 | 27 / 27 / 29 | 0 / 0 / 0 |
| 20 | 20 / 20 / 20 | 123 / 123 / 152 | 0 / 0 / 0 |
| 30 | 30 / 30 / 30 | 291 / 291 / 326 | 0 / 0 / 0 |
| trap | 1 / 2 / 2 | 20 / 20 / 1 | 0 / 1 / 0 |
| multi_trap | 2 / 4 / 4 | 42 / 43 / 3 | 0 / 2 / 0 |
| late_constraint | 5 / 6 / 6 | 30 / 1989866 / 15 | 0 / 104729 / 0 |

Trên dữ liệu dễ (10, 20, 30), cải tiến chưa có lợi vì tốn công đếm lựa chọn. Cải tiến có lợi rõ khi buổi khó nằm cuối danh sách.

## 6. Quy trình GitHub

```bash
git clone https://github.com/hieuphung27062007-debug/Btl_ctdl-GT.git
cd Btl_ctdl-GT
git checkout -b <ten-nhanh> origin/final-submission
git add <cac-file-cua-ban>
git commit -m "feat(...): mo ta ngan gon"
git push -u origin <ten-nhanh>
```

Mỗi việc có một Issue. Mở Pull Request vào `final-submission`, nhờ một bạn khác xem, merge bằng **Create a merge commit** để giữ lịch sử từng người. Cuối cùng mở Pull Request từ `final-submission` vào `main`.
