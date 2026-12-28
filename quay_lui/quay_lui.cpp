// ######## [QUANG] PHAN PHU TRACH: Nguyen Huy Quang (A53000) - Quay lui, doi chieu witness ########
// Thuat toan quay lui (Lec6): chon -> de quy -> neu tac thi go ra, chon cai khac
#include "quay_lui.h"

// Co the xep "buoi" vao (ca, phong) khi da co lich caXep/phongXep hay khong?
bool hopLe(int buoi, int ca, int phong, const vector<int>& caXep, const vector<int>& phongXep) {
    if (sucChua[phong] < siSo[buoi]) return false;
    for (int k = 0; k < (int)gvBan.size(); k++) {
        if (gvBan[k] == giangVien[buoi] && caBan[k] == ca) return false;
    }
    for (int j = 0; j < (int)maBuoi.size(); j++) {
        if (j == buoi || caXep[j] != ca) continue;
        if (phongXep[j] == phong) return false;          // trung phong
        if (lop[j] == lop[buoi]) return false;           // trung lop
        if (giangVien[j] == giangVien[buoi]) return false;  // trung giang vien
    }
    return true;
}

// Kiem tra lai toan bo lich sau khi xep
bool kiemTraLich(const vector<int>& caXep, const vector<int>& phongXep) {
    for (int i = 0; i < (int)maBuoi.size(); i++) {
        if (caXep[i] < 0 || caXep[i] >= SO_CA || phongXep[i] < 0) return false;
        if (!hopLe(i, caXep[i], phongXep[i], caXep, phongXep)) return false;
    }
    return true;
}

// Cac bien toan cuc phuc vu de quy
static vector<int> caHienTai, phongHienTai;
static long long gioiHan;
static bool biCat;
static int sauNhat;
static KetQua kq;

// Xep cac buoi tu vi tri i tro di
static bool thu(int i) {
    if (i == (int)maBuoi.size()) return true;  // truong hop co so

    for (int ca = 0; ca < SO_CA; ca++) {
        for (int p = 0; p < (int)maPhong.size(); p++) {
            if (sucChua[p] < siSo[i]) continue;
            if (!hopLe(i, ca, p, caHienTai, phongHienTai)) {
                kq.soXungDot++;
                continue;
            }
            if (gioiHan >= 0 && kq.soNut >= gioiHan) {
                biCat = true;
                return false;
            }

            caHienTai[i] = ca;  // chon
            phongHienTai[i] = p;
            kq.soNut++;
            if (i + 1 > sauNhat) {  // luu lich ban phan tot nhat
                sauNhat = i + 1;
                kq.caXep = caHienTai;
                kq.phongXep = phongHienTai;
            }

            if (thu(i + 1)) return true;  // de quy

            caHienTai[i] = -1;  // quay lui
            phongHienTai[i] = -1;
            if (biCat) return false;
            kq.soQuayLui++;
        }
    }
    return false;
}

KetQua chayQuayLui(long long gioiHanNut) {
    int n = maBuoi.size();
    caHienTai.assign(n, -1);
    phongHienTai.assign(n, -1);
    gioiHan = gioiHanNut;
    biCat = false;
    sauNhat = 0;
    kq.timDuoc = false;
    kq.voNghiem = false;
    kq.soNut = kq.soXungDot = kq.soQuayLui = 0;
    kq.caXep = caHienTai;
    kq.phongXep = phongHienTai;

    // Buoi khong co cho dat ngay tren lich rong => vo nghiem
    for (int i = 0; i < n; i++) {
        bool coCho = false;
        for (int ca = 0; ca < SO_CA; ca++) {
            for (int p = 0; p < (int)maPhong.size(); p++) {
                if (hopLe(i, ca, p, caHienTai, phongHienTai)) coCho = true;
            }
        }
        if (!coCho) {
            kq.voNghiem = true;
            return kq;
        }
    }

    kq.timDuoc = thu(0);
    kq.voNghiem = !kq.timDuoc && !biCat;  // bi cat thi khong duoc ket luan
    return kq;
}
