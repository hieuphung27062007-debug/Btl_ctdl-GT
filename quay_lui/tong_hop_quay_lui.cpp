// ######## [QUANG] PHAN PHU TRACH: Nguyen Huy Quang (A53000) - Quay lui, doi chieu witness ########
// TONG HOP PHAN QUAY LUI - Nguyen Huy Quang (A53000)
// Bien dich: g++ -std=c++17 -O2 tong_hop_quay_lui.cpp -o ql
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// ===== du_lieu.h =====
// Du lieu bai toan - Nguyen Huy Quang (A53000)

const int SO_CA = 20;  // 5 ngay x 4 ca

// Cac vector song song: phan tu thu i cua moi vector mo ta cung mot doi tuong
vector<string> maBuoi, lop, giangVien;
vector<int> siSo;
vector<string> maPhong;
vector<int> sucChua;
vector<string> gvBan;
vector<int> caBan;  // 0..19

int doiRaCa(int thu, int ca);
bool docDuLieu(string thuMuc);
bool docLich(string tep, vector<int>& caXep, vector<int>& phongXep);

// ===== quay_lui.h =====
// Thuat toan quay lui va kiem tra rang buoc - Nguyen Huy Quang (A53000)

struct KetQua {
    bool timDuoc;
    bool voNghiem;  // chi true khi da chung minh khong co lich
    long long soNut, soXungDot, soQuayLui;
    vector<int> caXep, phongXep;  // -1 = chua xep
};

bool hopLe(int buoi, int ca, int phong, const vector<int>& caXep, const vector<int>& phongXep);
bool kiemTraLich(const vector<int>& caXep, const vector<int>& phongXep);
KetQua chayQuayLui(long long gioiHanNut = -1);  // -1 = khong gioi han

// ===== du_lieu.cpp =====
// Doc tep CSV. Luu y: <fstream> la phan DUY NHAT ngoai noi dung Lec1 va Lec6.

int doiRaCa(int thu, int ca) {
    return (thu - 2) * 4 + (ca - 1);
}

// Tach mot dong CSV theo dau phay, bo khoang trang va ky tu xuong dong
static vector<string> tachDong(string dong) {
    vector<string> cot;
    string tu = "";
    for (int i = 0; i < (int)dong.size(); i++) {
        if (dong[i] == ',') {
            cot.push_back(tu);
            tu = "";
        } else if (dong[i] != ' ' && dong[i] != '\r') {
            tu += dong[i];
        }
    }
    cot.push_back(tu);
    return cot;
}

bool docDuLieu(string thuMuc) {
    maBuoi.clear(); lop.clear(); giangVien.clear(); siSo.clear();
    maPhong.clear(); sucChua.clear(); gvBan.clear(); caBan.clear();

    ifstream fBuoi((thuMuc + "/sessions.csv").c_str());
    ifstream fPhong((thuMuc + "/rooms.csv").c_str());
    ifstream fBan((thuMuc + "/busy.csv").c_str());
    if (!fBuoi || !fPhong || !fBan) return false;

    string dong;
    getline(fBuoi, dong);  // bo dong tieu de: id,subject,class,teacher,size
    while (getline(fBuoi, dong)) {
        vector<string> c = tachDong(dong);
        if (c.size() < 5) continue;
        maBuoi.push_back(c[0]);
        lop.push_back(c[2]);
        giangVien.push_back(c[3]);
        siSo.push_back(stoi(c[4]));
    }
    getline(fPhong, dong);  // room,capacity
    while (getline(fPhong, dong)) {
        vector<string> c = tachDong(dong);
        if (c.size() < 2) continue;
        maPhong.push_back(c[0]);
        sucChua.push_back(stoi(c[1]));
    }
    getline(fBan, dong);  // teacher,day,slot
    while (getline(fBan, dong)) {
        vector<string> c = tachDong(dong);
        if (c.size() < 3) continue;
        gvBan.push_back(c[0]);
        caBan.push_back(doiRaCa(stoi(c[1]), stoi(c[2])));
    }
    return !maBuoi.empty() && !maPhong.empty();
}

// Doc lich mau id,day,slot,room (witness.csv) - chi dung de doi chieu
bool docLich(string tep, vector<int>& caXep, vector<int>& phongXep) {
    ifstream f(tep.c_str());
    if (!f) return false;
    caXep.assign(maBuoi.size(), -1);
    phongXep.assign(maBuoi.size(), -1);

    string dong;
    getline(f, dong);
    while (getline(f, dong)) {
        vector<string> c = tachDong(dong);
        if (c.size() < 4) continue;
        for (int i = 0; i < (int)maBuoi.size(); i++) {
            if (maBuoi[i] != c[0]) continue;
            caXep[i] = doiRaCa(stoi(c[1]), stoi(c[2]));
            for (int r = 0; r < (int)maPhong.size(); r++) {
                if (maPhong[r] == c[3]) phongXep[i] = r;
            }
        }
    }
    return true;
}

// ===== quay_lui.cpp =====
// Thuat toan quay lui (Lec6): chon -> de quy -> neu tac thi go ra, chon cai khac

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

// ===== main.cpp =====
// Chuong trinh chay phan Quay lui. Cach dung: quay_lui <thu_muc_du_lieu>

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

