# Phần Quay lui – Nguyễn Huy Quang (A53000)

Bản độc lập của thuật toán quay lui, chỉ dùng kiến thức Lec1 và Lec6 (riêng phần đọc tệp dùng `<fstream>`).
Bản ghép vào chương trình nhóm nằm ở `src/backtracking_scheduler.cpp`.

| Tệp | Nội dung |
|---|---|
| `du_lieu.h`, `du_lieu.cpp` | Đọc dữ liệu CSV |
| `quay_lui.h`, `quay_lui.cpp` | Kiểm tra ràng buộc và thuật toán quay lui |
| `main.cpp` | Chương trình chạy |
| `test_quay_lui.cpp` | Kiểm thử và đối chiếu `witness.csv` |
| `tong_hop_quay_lui.cpp` | Toàn bộ chương trình trong một tệp (không gồm test) |

Chạy các lệnh từ thư mục gốc của kho mã:

```bash
g++ -std=c++17 -O2 quay_lui/du_lieu.cpp quay_lui/quay_lui.cpp quay_lui/main.cpp -o ql
./ql 05_TKB/trap

g++ -std=c++17 -O2 quay_lui/du_lieu.cpp quay_lui/quay_lui.cpp quay_lui/test_quay_lui.cpp -o ql_test
./ql_test
```

Trên Windows PowerShell chạy bằng `.\ql.exe 05_TKB/trap` và `.\ql_test.exe`.
