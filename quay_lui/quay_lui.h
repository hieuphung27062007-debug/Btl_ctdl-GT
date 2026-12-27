// ######## [QUANG] PHAN PHU TRACH: Nguyen Huy Quang (A53000) - Quay lui, doi chieu witness ########
// Thuat toan quay lui va kiem tra rang buoc - Nguyen Huy Quang (A53000)
#ifndef QUAY_LUI_H
#define QUAY_LUI_H

#include "du_lieu.h"

struct KetQua {
    bool timDuoc;
    bool voNghiem;  // chi true khi da chung minh khong co lich
    long long soNut, soXungDot, soQuayLui;
    vector<int> caXep, phongXep;  // -1 = chua xep
};

bool hopLe(int buoi, int ca, int phong, const vector<int>& caXep, const vector<int>& phongXep);
bool kiemTraLich(const vector<int>& caXep, const vector<int>& phongXep);
KetQua chayQuayLui(long long gioiHanNut = -1);  // -1 = khong gioi han

#endif
