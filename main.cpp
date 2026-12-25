#include "greedy.h"

int main(int argc, char** argv) {
    try {
        Data data = loadData(argc > 1 ? argv[1] : ".");
        vector<Placement> plan = greedy(data);
        reportMissing(data, plan);
        while (true) {
            cout << "\nTra cứu: 1-Lớp  2-Giảng viên  3-Phòng  0-Thoát: ";
            string choice, key;
            if (!getline(cin, choice) || trim(choice) == "0") break;
            choice = trim(choice);
            if (choice != "1" && choice != "2" && choice != "3") { cout << "Chọn 0-3.\n"; continue; }
            cout << "Nhập mã/tên: ";
            if (!getline(cin, key)) break;
            showSchedule(data, plan, choice[0] - '0', trim(key));
        }
    } catch (const exception& e) {
        cerr << "Lỗi: " << e.what() << "\n";
        return 1;
    }
}
