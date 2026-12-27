// ######## [QUANG] PHAN PHU TRACH: Nguyen Huy Quang (A53000) - Quay lui, doi chieu witness ########
// Du lieu bai toan - Nguyen Huy Quang (A53000)
#ifndef DU_LIEU_H
#define DU_LIEU_H

#include <string>
#include <vector>
using namespace std;

const int SO_CA = 20;  // 5 ngay x 4 ca

// Cac vector song song: phan tu thu i cua moi vector mo ta cung mot doi tuong
extern vector<string> maBuoi, lop, giangVien;
extern vector<int> siSo;
extern vector<string> maPhong;
extern vector<int> sucChua;
extern vector<string> gvBan;
extern vector<int> caBan;  // 0..19

int doiRaCa(int thu, int ca);
bool docDuLieu(string thuMuc);
bool docLich(string tep, vector<int>& caXep, vector<int>& phongXep);

#endif
