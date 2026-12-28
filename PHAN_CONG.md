# Phân công và câu hỏi vấn đáp

Đầu mỗi tệp code có nhãn `[KHANH]`, `[TRAM]`, `[QUANG]` hoặc `[HIEU]`. Tìm theo nhãn để mở đúng phần của mình.

## [KHANH] Dữ liệu, ràng buộc, chương trình chính
Tệp: `models`, `data_loader`, `validator`, `main.cpp`, `test_loader_validator.cpp`

- **Kiểm tra trùng phòng, lớp, giảng viên thế nào?** `ScheduleState` giữ ba bảng chiếm chỗ theo ca, nên mỗi lần kiểm tra là O(1).
- **Hai buổi cùng môn thì sao?** Mỗi buổi có mã riêng và được xếp riêng.
- **Sao phải kiểm tra lại sau khi xếp?** `validateSchedule` kiểm tra độc lập với thuật toán, để bắt lỗi của chính thuật toán.

## [TRAM] Tham lam, hiển thị và tra cứu
Tệp: `greedy_scheduler`, `display_and_report`

- **Tham lam chọn thế nào?** Theo thứ tự buổi trong tệp, lấy ca sớm nhất rồi phòng đủ chỗ đầu tiên, không gỡ lại.
- **Vì sao kẹt ở `trap`?** B1 chiếm ca 1, trong khi B2 chỉ học được ca 1.
- **Kẹt thì đã kết luận vô nghiệm chưa?** Chưa. Phải chạy quay lui.
- **Độ phức tạp?** O(n × 20 × R) cho phần xếp, với n buổi và R phòng.

## [QUANG] Quay lui và đối chiếu
Tệp: `backtracking_scheduler`, `test_backtracking.cpp`, thư mục `quay_lui/` (bản độc lập)

- **Quay lui làm gì?** Chọn chỗ, gọi đệ quy, nếu nhánh sau thất bại thì `unassign` và thử chỗ khác.
- **Khi nào kết luận vô nghiệm?** Khi đã duyệt hết và không bị dừng bởi `max_nodes`, hoặc có buổi không có chỗ nào ngay trên lịch rỗng.
- **Kết quả khác `witness.csv` có sai không?** Không, nếu đủ buổi và thỏa mọi ràng buộc.
- **Độ phức tạp xấu nhất?** Cỡ O((20R)^n).

## [HIEU] Cải tiến và so sánh
Tệp: `improved_scheduler`, `benchmark`

- **MRV là gì?** Xếp trước buổi còn ít chỗ hợp lệ nhất; nếu bằng nhau thì ưu tiên lớp đông hơn.
- **Forward checking ở đâu?** `chonBuoiTiepTheo` trả về -1 khi có buổi hết chỗ, nên quay lui ngay.
- **Khi nào chưa hiệu quả?** Bộ 10, 20, 30 không phải quay lui, nên công tính MRV làm chương trình chậm hơn.
- **Khi nào có ích?** `late_constraint`: buổi khó nằm cuối tệp.
- **Số xung đột đếm gì?** Số lần thử cặp (ca, phòng) không hợp lệ, không tính các lần đếm chỗ của MRV.
