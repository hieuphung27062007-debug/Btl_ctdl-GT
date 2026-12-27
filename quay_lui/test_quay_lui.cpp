// ######## [QUANG] PHAN PHU TRACH: Nguyen Huy Quang (A53000) - Quay lui, doi chieu witness ########
// Bo kiem thu va doi chieu witness.csv. Chay tu thu muc goc cua du an.
#include "quay_lui.h"

#include <iostream>

static int dat = 0, truot = 0;

static void kiem(bool dung, string ten) {
    cout << (dung ? "[PASS] " : "[FAIL] ") << ten << endl;
    if (dung) dat++;
    else truot++;
}

static void testCoLich(string thuMuc) {
    if (!docDuLieu(thuMuc)) {
        kiem(false, thuMuc + ": doc du lieu");
        return;
    }
    KetQua kq = chayQuayLui();
    kiem(kq.timDuoc && !kq.voNghiem && kiemTraLich(kq.caXep, kq.phongXep),
         thuMuc + ": lich day du, hop le");

    vector<int> caMau, phongMau;
    if (!docLich(thuMuc + "/witness.csv", caMau, phongMau)) return;
    kiem(kiemTraLich(caMau, phongMau), thuMuc + ": witness.csv hop le");
    int trung = 0;
    for (int i = 0; i < (int)maBuoi.size(); i++) {
        if (kq.caXep[i] == caMau[i] && kq.phongXep[i] == phongMau[i]) trung++;
    }
    cout << "       trung witness " << trung << "/" << maBuoi.size() << " buoi\n";
}

static void testVoNghiem(string thuMuc) {
    if (!docDuLieu(thuMuc)) {
        kiem(false, thuMuc + ": doc du lieu");
        return;
    }
    KetQua kq = chayQuayLui();
    kiem(!kq.timDuoc && kq.voNghiem, thuMuc + ": vo nghiem");
}

int main() {
    testCoLich("05_TKB/sample");
    testCoLich("05_TKB/trap");
    testCoLich("05_TKB/10");
    testCoLich("05_TKB/20");
    testCoLich("05_TKB/30");
    testCoLich("tests/custom_tests/same_subject_diff_id");
    testCoLich("tests/custom_tests/multi_trap");
    testVoNghiem("05_TKB/no_slot");
    testVoNghiem("05_TKB/small_room");
    testVoNghiem("05_TKB/same_class");

    if (docDuLieu("05_TKB/30")) {
        KetQua kq = chayQuayLui(5);
        kiem(!kq.timDuoc && !kq.voNghiem && kq.soNut == 5, "gioi han 5 nut: khong ket luan vo nghiem");
    } else {
        kiem(false, "doc 05_TKB/30");
    }

    cout << "\nTONG KET: " << dat << " PASS | " << truot << " FAIL\n";
    return truot == 0 ? 0 : 1;
}
