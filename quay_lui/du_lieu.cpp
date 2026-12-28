// ######## [QUANG] PHAN PHU TRACH: Nguyen Huy Quang (A53000) - Quay lui, doi chieu witness ########
// Doc tep CSV. Luu y: <fstream> la phan DUY NHAT ngoai noi dung Lec1 va Lec6.
#include "du_lieu.h"

#include <fstream>

vector<string> maBuoi, lop, giangVien;
vector<int> siSo;
vector<string> maPhong;
vector<int> sucChua;
vector<string> gvBan;
vector<int> caBan;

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
