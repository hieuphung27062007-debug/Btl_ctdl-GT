// ######## [KHANH] PHAN PHU TRACH: Le Gia Khanh (A48572) - Du lieu, rang buoc, chuong trinh chinh ########
#ifndef TKB_MODELS_H
#define TKB_MODELS_H

#include <array>
#include <cstddef>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace tkb {

// ============================================================================
// Hang so mien thoi gian (Thu Hai = 2 .. Thu Sau = 6, Ca 1 .. Ca 4)
// ============================================================================
constexpr int MIN_DAY = 2;
constexpr int MAX_DAY = 6;
constexpr int NUM_DAYS = MAX_DAY - MIN_DAY + 1;  // 5 ngay

constexpr int MIN_SLOT = 1;
constexpr int MAX_SLOT = 4;
constexpr int NUM_SLOTS_PER_DAY = MAX_SLOT - MIN_SLOT + 1;  // 4 ca/ngay

constexpr int TOTAL_TIMESLOTS = NUM_DAYS * NUM_SLOTS_PER_DAY;  // 20 ca/tuan

inline bool isValidDay(int day) {
    return day >= MIN_DAY && day <= MAX_DAY;
}

inline bool isValidSlot(int slot) {
    return slot >= MIN_SLOT && slot <= MAX_SLOT;
}

inline bool isValidTime(int day, int slot) {
    return isValidDay(day) && isValidSlot(slot);
}

// Chuyen (day, slot) -> chi so phang [0..19], tra ve -1 neu ngoai mien
inline int toTimeIndex(int day, int slot) {
    if (!isValidTime(day, slot)) {
        return -1;
    }
    return (day - MIN_DAY) * NUM_SLOTS_PER_DAY + (slot - MIN_SLOT);
}

// Chuyen chi so phang [0..19] -> {day, slot}, tra ve {-1, -1} neu khong hop le
inline std::pair<int, int> fromTimeIndex(int time_idx) {
    if (time_idx < 0 || time_idx >= TOTAL_TIMESLOTS) {
        return {-1, -1};
    }
    int day = MIN_DAY + (time_idx / NUM_SLOTS_PER_DAY);
    int slot = MIN_SLOT + (time_idx % NUM_SLOTS_PER_DAY);
    return {day, slot};
}

std::string formatDay(int day);
std::string formatTimeSlot(int day, int slot);

// ============================================================================
// Cau truc du lieu dau vao chuan hoa (Giai doan 1 - Le Gia Khanh)
// ============================================================================

struct Session {
    std::string id;          // Ma buoi hoc duy nhat (vd: B1, B2) - tach rieng cac buoi cung mon
    std::string subject;     // Ma mon hoc (vd: M0, M1)
    std::string class_name;  // Ma lop (vd: L0, L1)
    std::string teacher;     // Ma giang vien (vd: G0, G1)
    int size = 0;            // Si so (> 0)

    // Cac chi so nguyen hoa (duoc data_loader / rebuildIndexes tu dong dien)
    // giup kiem tra rang buoc O(1) bang mang trong cac thuat toan lap lich.
    int session_idx = -1;
    int class_idx = -1;
    int teacher_idx = -1;
    int subject_idx = -1;
};

struct Room {
    std::string id;    // Ma phong (vd: P1, P2)
    int capacity = 0;  // Suc chua (> 0)

    int room_idx = -1;
};

struct BusySlot {
    std::string teacher;  // Ma giang vien
    int day = 0;          // 2..6
    int slot = 0;         // 1..4
};

// Mot dong phan cong trong thoi khoa bieu
struct Assignment {
    std::string session_id;
    int day = 0;
    int slot = 0;
    std::string room_id;
};

// Tap hop cac phan cong tao thanh thoi khoa bieu (hoan chinh hoac ban phan)
struct Schedule {
    std::vector<Assignment> assignments;

    bool empty() const { return assignments.empty(); }
    std::size_t size() const { return assignments.size(); }

    const Assignment* findBySessionId(const std::string& session_id) const;
};

// Du lieu bai toan da doc va chuan hoa tu sessions.csv, rooms.csv, busy.csv
struct ProblemData {
    std::string dataset_name;
    std::string dataset_dir;

    std::vector<Session> sessions;
    std::vector<Room> rooms;
    std::vector<BusySlot> busy_list;

    // Danh sach thuc the duy nhat (sap xep theo thu tu tang dan)
    std::vector<std::string> classes;
    std::vector<std::string> teachers;
    std::vector<std::string> subjects;

    // Bang bam tra cuu O(1): ma chuoi -> chi so mang
    std::unordered_map<std::string, int> session_index;
    std::unordered_map<std::string, int> room_index;
    std::unordered_map<std::string, int> class_index;
    std::unordered_map<std::string, int> teacher_index;
    std::unordered_map<std::string, int> subject_index;

    // Ma tran lich ban cua giang vien: teacher_busy[teacher_idx][time_idx] == true neu ban
    std::vector<std::array<bool, TOTAL_TIMESLOTS>> teacher_busy;

    // Nhom cac buoi cung mon (nhung khac ma id) de doi chieu va bao cao
    std::unordered_map<std::string, std::vector<int>> subject_to_sessions;

    // Danh sach chi so phong du cho cho tung buoi (tien xu ly)
    std::vector<std::vector<int>> suitable_rooms;

    // Danh sach chi so phong du cho duoc sap tang dan theo suc chua (huu ich cho heuristic)
    std::vector<std::vector<int>> suitable_rooms_by_capacity;

    // Xay dung / cap nhat toan bo chi so, bang bam va ma tran ban
    void rebuildIndexes();

    // Cac ham tien ich tra cuu nhanh O(1)
    const Session* findSession(const std::string& id) const;
    const Room* findRoom(const std::string& id) const;
    int getSessionIndex(const std::string& id) const;
    int getRoomIndex(const std::string& id) const;
    int getTeacherIndex(const std::string& teacher) const;
    int getClassIndex(const std::string& class_name) const;

    bool isTeacherBusy(int teacher_idx, int day, int slot) const;
    bool isTeacherBusyByTimeIndex(int teacher_idx, int time_idx) const;
    bool isTeacherBusy(const std::string& teacher, int day, int slot) const;

    bool roomFitsSession(int room_idx, int session_idx) const;
    int countTeacherFreeSlots(int teacher_idx) const;
    int countSharedSubjectGroups() const;
};

// ============================================================================
// Cau truc kiem tra rang buoc, phan tich xung dot va ket qua lap lich chung
// ============================================================================

enum class ViolationType {
    INVALID_SESSION,    // Ma buoi khong ton tai
    INVALID_ROOM,       // Ma phong khong ton tai
    INVALID_TIME,       // Ngay/ca ngoai pham vi (2..6, 1..4)
    ROOM_TOO_SMALL,     // Suc chua phong < si so buoi
    TEACHER_BUSY,       // Giang vien ban theo busy.csv
    ROOM_CONFLICT,      // Trung phong trong cung ca
    CLASS_CONFLICT,     // Trung lop trong cung ca
    TEACHER_CONFLICT,   // Trung giang vien trong cung ca
    DUPLICATE_SESSION,  // Mot buoi xuat hien > 1 lan
    MISSING_SESSION     // Mot buoi chua duoc xep
};

std::string violationTypeToString(ViolationType type);

struct Violation {
    ViolationType type = ViolationType::INVALID_SESSION;
    std::string session_id;
    std::string other_session_id;  // Buoi thu hai neu la xung dot cap
    int day = 0;
    int slot = 0;
    std::string room_id;
    std::string resource;          // Tai nguyen gay xung dot (vd: P1, L1, G1)
    std::string message;           // Mo ta chi tiet
};

struct ValidationReport {
    bool is_valid_partial = true;    // Khong vi pham rang buoc cung nao tren cac buoi da xep
    bool is_complete = false;        // Moi buoi xuat hien dung 1 lan
    bool is_valid_complete = false;  // is_valid_partial && is_complete
    int scheduled_unique_count = 0;  // So buoi hop le duy nhat da duoc xep
    int total_sessions = 0;
    std::vector<std::string> missing_sessions;
    std::vector<Violation> violations;
};

// Phan tich tro ngai cu the cua 1 buoi chua xep duoc
struct ObstacleAnalysis {
    std::string session_id;
    bool no_room_large_enough = false;
    int teacher_free_slots = 0;
    int blocked_by_teacher_busy = 0;
    int blocked_by_class_conflict = 0;
    int blocked_by_teacher_conflict = 0;
    int blocked_by_room_conflict = 0;
    std::vector<std::string> blocking_sessions;
    std::string summary;
};

// Cau truc ket qua thong nhat cho ca 3 thuat toan: Greedy, Backtracking, Improved
struct ScheduleResult {
    std::string algorithm_name;
    Schedule schedule;

    bool is_complete = false;        // Xep du 100% so buoi
    bool is_valid = false;           // Da qua module validator xac nhan hop le
    bool proved_infeasible = false;  // Chi true khi thuat toan vet can chung minh vo nghiem

    std::vector<std::string> unscheduled_sessions;
    std::vector<ObstacleAnalysis> obstacles;

    // Chi so do luong cho Yeu cau (d) va Phan cai tien
    long long conflict_count = 0;   // So lan thu gap xung dot / bi tu choi
    long long backtrack_count = 0;  // So lan quay lui (thu lai)
    long long nodes_visited = 0;    // So trang thai / nhanh da xet
    double elapsed_ms = 0.0;        // Thoi gian chay thuat toan (ms), KHONG gom doc/ghi file

    ValidationReport validation;    // Ket qua tu validator::validateSchedule
};

}  // namespace tkb

#endif  // TKB_MODELS_H
