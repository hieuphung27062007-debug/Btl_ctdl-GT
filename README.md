# Sắp xếp thời khóa biểu (Đề tài 05)

## Biên dịch và chạy
```
g++ -std=c++17 -O2 main.cpp -o tkb
./tkb data
```

## Dữ liệu
Thư mục dữ liệu gồm ba tệp, dòng đầu là tiêu đề:
- `sessions.csv`: id, subject, class, teacher, size
- `rooms.csv`: room, capacity
- `busy.csv`: teacher, day (2-6), slot (1-4)

## Đã có
- Xếp lịch bằng thuật toán tham lam
- Tra cứu lịch theo lớp, giảng viên, phòng
- Liệt kê buổi chưa xếp và trở ngại ở từng ca

## Ví dụ
`data/` mô phỏng ví dụ trap: tham lam xếp được 1/2 buổi, B2 bị kẹt.
