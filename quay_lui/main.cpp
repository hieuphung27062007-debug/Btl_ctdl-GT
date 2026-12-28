// ######## [QUANG] PHAN PHU TRACH: Nguyen Huy Quang (A53000) - Quay lui, doi chieu witness ########
// Chuong trinh chay phan Quay lui. Cach dung: quay_lui <thu_muc_du_lieu>
#include "quay_lui.h"

#include <iostream>

int main(int argc, char* argv[]) {
    string thuMuc;
    if (argc > 1) {
        thuMuc = argv[1];
    } else {
        cout << "Thu muc du lieu (vd 05_TKB/trap): ";
        cin >> thuMuc;
    }
    if (!docDuLieu(thuMuc)) {
        cout << "Khong doc duoc du lieu trong " << thuMuc << endl;
        return 1;
    }

    KetQua kq = chayQuayLui();
    if (kq.timDuoc) {
        cout << "TIM DUOC LICH DAY DU\nBuoi  Thu  Ca  Phong\n";
    } else {
        cout << (kq.voNghiem ? "VO NGHIEM" : "CHUA CO KET LUAN") << ". Lich ban phan:\n";
    }
    for (int i = 0; i < (int)maBuoi.size(); i++) {
        if (kq.caXep[i] < 0) {
            cout << maBuoi[i] << "  chua xep duoc\n";
            continue;
        }
        cout << maBuoi[i] << "  " << kq.caXep[i] / 4 + 2 << "  " << kq.caXep[i] % 4 + 1
             << "  " << maPhong[kq.phongXep[i]] << endl;
    }
    cout << "So nut: " << kq.soNut << " | Xung dot: " << kq.soXungDot
         << " | Quay lui: " << kq.soQuayLui << endl;
    if (kq.timDuoc) {
        cout << "Kiem tra lai rang buoc: "
             << (kiemTraLich(kq.caXep, kq.phongXep) ? "HOP LE" : "SAI") << endl;
    }
    return 0;
}
