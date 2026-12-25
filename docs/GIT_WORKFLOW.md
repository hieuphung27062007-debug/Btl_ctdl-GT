# Quy Trình Làm Việc Trên GitHub (Đạt Trọn 1,0 Điểm GitHub)

Theo yêu cầu trong `De_BTL_CTDL_GT.pdf` (trang 9):
> *"Ghi rõ phân công trong báo cáo. Dùng Issue để giao việc, commit bằng tài khoản cá nhân và rà soát mã qua pull request. README cần có lệnh biên dịch, cách chạy và ví dụ. Nếu kho mã riêng tư, cấp quyền đọc cho giảng viên."*

---

## 1. Cấu trúc nhánh (Branching Strategy)

Không push trực tiếp lên `main` (trừ commit khởi tạo Giai đoạn 1 của Trưởng nhóm). Mỗi thành viên làm việc trên nhánh riêng theo quy ước:

| Thành viên | Nhánh làm việc đề xuất | Issue tương ứng |
| :--- | :--- | :--- |
| Lê Gia Khánh (`a48572`) | `feat/core-loader-validator` | `#1 Thiết kế cấu trúc dữ liệu, data_loader, validator và khung main` |
| Trần Ngọc Trâm (`A52868`) | `feat/greedy-and-display` | `#2 Cài đặt thuật toán Tham lam và module tra cứu/hiển thị lịch` |
| Nguyễn Huy Quang (`A53000`) | `feat/backtracking-witness` | `#3 Cài đặt thuật toán Quay lui, kiểm chứng witness và phân tích vô nghiệm` |
| Phùng Minh Hiếu (`A53123`) | `feat/improved-and-benchmark` | `#4 Cài đặt thuật toán Cải tiến (Heuristic) và chạy thực nghiệm 10/20/30` |

---

## 2. Các bước thực hiện chuẩn cho từng thành viên

### Bước 1: Clone kho mã và tạo nhánh cá nhân
```bash
git clone https://github.com/hieuphung27062007-debug/Btl_ctdl-GT.git
cd Btl_ctdl-GT
git checkout -b feat/<ten-nhanh-cua-ban>
```

### Bước 2: Biên dịch thử khung sườn trước khi code
```powershell
# Trên Windows PowerShell
.\build.ps1 -RunTests
```
Đảm bảo toàn bộ test của `data_loader` & `validator` đang PASS.

### Bước 3: Code và commit theo từng bước nhỏ (dùng tài khoản GitHub cá nhân!)
```bash
git config user.name "Ho Ten Cua Ban"
git config user.email "email-github-cua-ban@example.com"

git status
git add src/<file-cua-ban>.cpp
git commit -m "feat(greedy): cai dat thuat toan tham lam chon ca som nhat (#2)"
git push -u origin feat/<ten-nhanh-cua-ban>
```

### Bước 4: Mở Pull Request (PR) & Review
1. Vào GitHub -> tab **Pull Requests** -> **New pull request** từ `feat/<ten-nhanh>` vào `main`.
2. Mô tả ngắn trong PR:
   - Liên kết Issue (`Closes #2`).
   - Nêu rõ đã biên dịch không lỗi và chạy test nào (kèm kết quả).
3. Tag **Trưởng nhóm (`Lê Gia Khánh`)** và ít nhất 1 thành viên khác vào review trước khi bấm **Merge**.

### Bước 5: Cập nhật code mới nhất từ `main`
Sau khi PR của bạn khác được merge vào `main`:
```bash
git checkout main
git pull origin main
git checkout feat/<ten-nhanh-cua-ban>
git merge main
```

---

## 3. Quy ước đặt tên Commit (Conventional Commits)

- `feat(<module>): ...` — thêm tính năng mới (vd: `feat(backtracking): them ham quay lui su dung ScheduleState`)
- `fix(<module>): ...` — sửa lỗi (vd: `fix(loader): xu ly UTF-8 BOM tren Windows`)
- `test(<module>): ...` — bổ sung ca kiểm thử
- `docs: ...` — cập nhật README, đặc tả giao diện, báo cáo
- `refactor(<module>): ...` — tối ưu mã nguồn nhưng không đổi hành vi
