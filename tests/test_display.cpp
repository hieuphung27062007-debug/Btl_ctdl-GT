// ######## [TRAM] PHAN PHU TRACH: Tran Ngoc Tram (A52868) - Kiem thu tra cuu ########
// Chay tu thu muc goc cua du an.
#include "data_loader.h"
#include "display_and_report.h"

#include <iostream>
#include <sstream>
#include <string>

namespace {
int passed = 0;
int failed = 0;

void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << "\n";
    ok ? ++passed : ++failed;
}

// Chay ham in va tra ve noi dung da in ra man hinh
template <typename F>
std::string capture(F f) {
    std::ostringstream out;
    auto* old = std::cout.rdbuf(out.rdbuf());
    f();
    std::cout.rdbuf(old);
    return out.str();
}

bool has(const std::string& text, const std::string& part) {
    return text.find(part) != std::string::npos;
}
}  // namespace

int main() {
    const auto loaded = tkb::loadProblemFromDirectory("05_TKB/sample");
    if (!loaded.ok) {
        std::cout << "[FAIL] khong nap duoc 05_TKB/sample\n";
        return 1;
    }
    const auto& data = loaded.data;

    // Lich dat san, co y dao thu tu de kiem tra viec sap xep theo ca
    tkb::Schedule lich;
    lich.assignments.push_back({"B1", 2, 2, "P1"});
    lich.assignments.push_back({"B2", 2, 1, "P1"});

    const auto byClass = capture([&] { tkb::printScheduleByClass(data, lich, "L1"); });
    const auto byTeacher = capture([&] { tkb::printScheduleByTeacher(data, lich, "G1"); });
    const auto byRoom = capture([&] { tkb::printScheduleByRoom(data, lich, "P1"); });

    for (const auto& out : {byClass, byTeacher, byRoom}) {
        const auto b1 = out.find("Thu 2, ca 2 | buoi B1");
        const auto b2 = out.find("Thu 2, ca 1 | buoi B2");
        check(b1 != std::string::npos && b2 != std::string::npos && b2 < b1,
              "du ngay, ca, ma buoi va sap theo ca");
    }

    check(has(capture([&] { tkb::printScheduleByClass(data, lich); }), "== Lop L1 =="),
          "bo trong ma: in tat ca lop");
    check(has(capture([&] { tkb::printScheduleByRoom(data, lich, "X9"); }), "Khong tim thay"),
          "ma phong khong ton tai");
    check(has(capture([&] { tkb::printScheduleByTeacher(data, tkb::Schedule{}, "G1"); }),
              "khong co buoi nao"),
          "lich rong");

    std::cout << "TONG KET: " << passed << " PASS | " << failed << " FAIL\n";
    return failed == 0 ? 0 : 1;
}
