# Khung Báo Cáo Bài Tập Lớn — Đề Tài 05 (`05_TKB`): Sắp Xếp Thời Khóa Biểu

> Tài liệu này bám sát **Bố cục báo cáo 5 chương** trong `De_BTL_CTDL_GT.pdf` (trang 9). Chương 1 và Chương 2 (phần cốt lõi của Trưởng nhóm Lê Gia Khánh) đã được soạn chi tiết sẵn để ghép nối với Chương 3, 4, 5 của cả nhóm ở Giai đoạn 4.

---

## Chương 1. Đặt vấn đề *(Phụ trách chính: Lê Gia Khánh - a48572)*

### 1.1. Mục tiêu bài toán
Xây dựng chương trình bằng ngôn ngữ **C++17** giải quyết bài toán **Sắp xếp Thời khóa biểu (05_TKB)** cho một khoa trong khung thời gian từ **Thứ Hai đến Thứ Sáu** (`day = 2..6`), mỗi ngày **4 ca học** (`slot = 1..4`, tổng cộng 20 ca/tuần). Chương trình cần:
1. Đọc, chuẩn hóa và kiểm tra tính hợp lệ của dữ liệu đầu vào từ các tệp CSV, chạy được trên cả bộ dữ liệu cung cấp lẫn dữ liệu mới.
2. Cài đặt và so sánh ít nhất 2 thuật toán gốc (**Tham lam — Greedy** và **Quay lui — Backtracking**) cùng **1 phiên bản Cải tiến (Heuristic)**.
3. Kiểm tra độc lập toàn bộ ràng buộc cứng sau khi xếp lịch; chỉ ra các buổi còn thiếu và nguyên nhân/tài nguyên xung đột khi thuật toán bị kẹt; chỉ kết luận vô nghiệm sau khi đã kiểm chứng bằng quay lui.
4. Hỗ trợ tra cứu lịch trực quan theo **Lớp**, **Giảng viên** và **Phòng học**.

### 1.2. Đầu vào và Đầu ra
- **Đầu vào** (một thư mục bài toán gồm 3 tệp CSV chuẩn có tiêu đề):
  - `rooms.csv` (`room,capacity`): mã phòng và sức chứa ($> 0$).
  - `sessions.csv` (`id,subject,class,teacher,size`): mã buổi duy nhất, mã môn, mã lớp, mã giảng viên và sĩ số ($> 0$). Các buổi cùng môn nhưng khác mã `id` phải được tách riêng và xếp độc lập.
  - `busy.csv` (`teacher,day,slot`): danh sách các ca bận của giảng viên (`day` $\in [2, 6]$, `slot` $\in [1, 4]$). Mọi ca không xuất hiện trong tệp này được hiểu là giảng viên rảnh.
  - *(Tệp `witness.csv` có định dạng `id,day,slot,room` chỉ dùng để đối chiếu sau khi chạy, không dùng làm đầu vào cho thuật toán).*
- **Đầu ra**:
  - Thời khóa biểu gán mỗi buổi học vào đúng một bộ `(day, slot, room)` thỏa mãn đồng thời 6 ràng buộc cứng:
    1. Mỗi buổi xuất hiện **đúng 1 lần** trong lịch hoàn chỉnh.
    2. **Đủ chỗ**: $\text{capacity}(\text{room}) \ge \text{size}(\text{session})$.
    3. **Giảng viên rảnh**: $(\text{teacher}, \text{day}, \text{slot}) \notin \text{busy}$.
    4. **Không trùng phòng** trong cùng một `(day, slot)`.
    5. **Không trùng lớp** trong cùng một `(day, slot)`.
    6. **Không trùng giảng viên** trong cùng một `(day, slot)`.
  - Nếu chưa xếp được đầy đủ: liệt kê danh sách buổi còn thiếu kèm phân tích trở ngại cụ thể.
  - Bảng thống kê so sánh giữa các thuật toán (số buổi xếp được, tính hợp lệ, số xung đột, số lần quay lui, thời gian chạy thuần).

### 1.3. Ví dụ minh họa (Trường hợp `trap`)
Xét bộ dữ liệu `05_TKB/trap` gồm phòng `P1` (sức chứa 40) và 2 buổi của lớp `L1`:
- `B1` (M1, L1, G1, sĩ số 35): giảng viên `G1` rảnh ở **(Thứ 2, Ca 1)** và **(Thứ 2, Ca 2)**.
- `B2` (M2, L1, G2, sĩ số 35): giảng viên `G2` chỉ rảnh duy nhất ở **(Thứ 2, Ca 1)**.

Nếu thuật toán Tham lam duyệt theo thứ tự `B1 -> B2` và chọn ca sớm nhất, `B1` sẽ chiếm `(Thứ 2, Ca 1, P1)` khiến `B2` không còn ca khả dụng (bị chặn bởi xung đột phòng `P1` và lớp `L1` với `B1`). Ngược lại, thuật toán Quay lui hoàn tác quyết định của `B1` để xếp `B2 -> (Thứ 2, Ca 1, P1)` và `B1 -> (Thứ 2, Ca 2, P1)`, thu được lịch hoàn chỉnh hợp lệ khớp với `witness.csv`.

---

## Chương 2. Phân tích và thiết kế *(Phụ trách chính: Lê Gia Khánh - a48572)*

### 2.1. Kiến trúc phân rã module
Chương trình được tổ chức theo kiến trúc phân lớp (layered modular design) nhằm tách biệt rõ tầng dữ liệu/ràng buộc với tầng thuật toán và tầng trình diễn:
1. **Tầng Mô hình dữ liệu (`models.h/.cpp`)**: định nghĩa toàn bộ thực thể (`Session`, `Room`, `BusySlot`, `Assignment`, `Schedule`, `ProblemData`, `ValidationReport`, `ObstacleAnalysis`, `ScheduleResult`).
2. **Tầng Nạp & Chuẩn hóa dữ liệu (`data_loader.h/.cpp`)**: đọc CSV an toàn (hỗ trợ UTF-8 BOM, CRLF, khoảng trắng thừa), kiểm tra chặt chẽ kiểu dữ liệu và miền giá trị, tách riêng các buổi cùng môn khác mã, phát hiện dữ liệu lỗi ngay từ đầu.
3. **Tầng Kiểm tra ràng buộc dùng chung (`validator.h/.cpp`)**: cung cấp 2 tầng kiểm tra:
   - `ScheduleState`: kiểm tra, gán và hoàn tác trong thời gian $O(1)$ cho các bộ giải.
   - `validateSchedule`: xác minh độc lập toàn bộ 9 nhóm ràng buộc trên lịch đầu ra.
   - `checkNecessaryConditions` & `diagnoseSession`: phát hiện nhanh bất khả thi theo điều kiện cần và giải thích chi tiết tài nguyên xung đột.
4. **Tầng Thuật toán lập lịch**: `greedy_scheduler` (Trần Ngọc Trâm), `backtracking_scheduler` (Nguyễn Huy Quang), `improved_scheduler` (Phùng Minh Hiếu).
5. **Tầng Hiển thị, Benchmark & Điều phối**: `display_and_report` (Trâm), `benchmark` (Hiếu), `main.cpp` (Khánh).

### 2.2. Thiết kế cấu trúc dữ liệu và phân tích độ phức tạp lưu trữ
Để tránh việc so sánh chuỗi (`std::string`) và tra cứu bảng băm lặp đi lặp lại trong vòng lặp đệ quy của Quay lui, module `data_loader` thực hiện **chuẩn hóa nguyên hóa (Integer Indexing)** ngay sau khi đọc tệp:
- Ánh xạ các mã `session_id`, `room_id`, `class_name`, `teacher`, `subject` sang chỉ số nguyên liên tục $0 \dots N-1$ thông qua `std::unordered_map<std::string, int>` (xây dựng một lần trong $O(S + R + B)$).
- Biểu diễn lịch bận bằng ma trận cố định `std::vector<std::array<bool, 20>> teacher_busy`: kiểm tra `isTeacherBusy(teacher_idx, time_idx)` chỉ tốn **$O(1)$**.
- Tiền xử lý danh sách phòng đủ chỗ cho từng buổi:
  - `suitable_rooms[s_idx]`: theo thứ tự gốc trong `rooms.csv`.
  - `suitable_rooms_by_capacity[s_idx]`: sắp tăng dần theo sức chứa (phục vụ chiến lược Best-Fit ở phiên bản cải tiến).
- Trong `ScheduleState`, sử dụng 3 bảng chiếm dụng cố định theo 20 ca học:
  - `room_occupant[20][R]`
  - `class_occupant[20][C]`
  - `teacher_occupant[20][T]`
  Lưu trực tiếp `session_idx` đang chiếm (hoặc `-1` nếu trống). Nhờ đó:
  - `canAssign`, `assign`, `unassign` đều có độ phức tạp thời gian **$O(1)$** và không cấp phát bộ nhớ động trên nhánh nóng.
  - Khi xảy ra xung đột, hệ thống lập tức biết chính xác buổi nào (`other_session_id`) đang chiếm phòng/lớp/giảng viên để phục vụ giải thích trở ngại.
  - Tổng bộ nhớ phụ của `ScheduleState` chỉ là $O(S + 20 \cdot (R + C + T))$, cực nhỏ và thân thiện với bộ nhớ đệm CPU (cache-friendly).

---

## Chương 3. Thuật toán và cài đặt *(Ghép phần của Trâm, Quang, Hiếu)*

- **3.1. Thuật toán Tham lam (Greedy)** *(Trần Ngọc Trâm - A52868)*: ý tưởng, giả mã, ví dụ chạy tay trên `trap`, ưu/nhược điểm, độ phức tạp thời gian $O(S \cdot 20 \cdot R)$.
- **3.2. Thuật toán Quay lui (Backtracking)** *(Nguyễn Huy Quang - A53000)*: không gian trạng thái, giả mã đệ quy với `ScheduleState`, cách kiểm chứng `witness.csv`, phân tích độ phức tạp trường hợp xấu nhất $O((20 \cdot R)^S)$ và chứng minh vô nghiệm (`no_slot`, `small_room`, `same_class`).
- **3.3. Phiên bản Cải tiến (Heuristic)** *(Phùng Minh Hiếu - A53123)*: trình bày động cơ cải tiến (MRV + Best-Fit Room + Forward Checking + kiểm tra điều kiện cần), giả mã, độ phức tạp và phân tích đánh đổi overhead vs. số lần quay lui.

---

## Chương 4. Kiểm thử và đánh giá *(Ghép kết quả của cả 4 thành viên)*

- **4.1. Danh sách ca kiểm thử** *(tối thiểu 5 ca chuẩn + 3 ca nhóm tự xây dựng)*:
  - Các ca chuẩn trong `05_TKB`: `sample`, `trap`, `10`, `20`, `30`, `no_slot`, `small_room`, `same_class`.
  - Các ca nhóm tự xây dựng trong `tests/custom_tests`:
    1. `same_subject_diff_id`: 3 buổi cùng môn `M1` khác mã `B1, B2, B3` + `busy.csv` rỗng.
    2. `multi_trap`: bẫy chọn phòng lớn trước (`P2(50)` đứng trước `P1(30)`), chứng minh lợi ích của Best-Fit + MRV.
    3. `invalid_data`: kiểm thử phát hiện dữ liệu lỗi (mã trùng, sĩ số âm, sức chứa 0, ngày/ca ngoài miền).
  - Kết quả kiểm thử tự động module `data_loader` & `validator` (`tests/test_loader_validator.cpp`).
- **4.2. Bảng số liệu và biểu đồ so sánh 3 phiên bản** *(Phùng Minh Hiếu)*: so sánh trên bộ `10`, `20`, `30`, `trap`, `multi_trap`, `no_slot`, `small_room`, `same_class` (cùng máy, loại trừ thời gian I/O).
- **4.3. Nhận xét và giải thích trường hợp cải tiến có ích / chưa hiệu quả** *(Hiếu & Khánh)*.

---

## Chương 5. Kết luận *(Tổng hợp: Lê Gia Khánh cùng cả nhóm)*

- Đánh giá mức độ hoàn thành theo từng yêu cầu đề bài (a, b, c, d, cải tiến).
- Hạn chế hiện tại (chưa xét ràng buộc mềm như hạn chế học quá nhiều ca liên tiếp, cân bằng tải phòng, giao diện đồ họa).
- Hướng phát triển (thêm hàm mục tiêu tối ưu mềm, hỗ trợ xuất lịch Excel/HTML, bổ sung kỹ thuật AC-3 / Conflict-Directed Backjumping).
