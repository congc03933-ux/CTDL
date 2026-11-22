#include "QuanLy.h"
#include <iostream>
#include <iomanip>
#include <vector>

using namespace std;

static int layThuTuChuCaiViet(const string& ch) {
    static const string bangChuCai[SO_NHOM] = {
        u8"aA\u00E0\u00C0\u00E1\u00C1\u1EA3\u1EA2\u00E3\u00C3\u1EA1\u1EA0", // 0: a
        u8"\u0103\u0102\u1EB1\u1EB0\u1EAF\u1EAE\u1EB3\u1EB2\u1EB5\u1EB4\u1EB7\u1EB6", // 1: ă
        u8"\u00E2\u00C2\u1EA7\u1EA6\u1EA5\u1EA4\u1EA9\u1EA8\u1EAB\u1EAA\u1EAD\u1EAC", // 2: â
        "bB",                                                                        // 3: b
        "cC",                                                                        // 4: c
        "dD",                                                                        // 5: d
        u8"\u0111\u0110",                                                            // 6: đ
        u8"eE\u00E8\u00C8\u00E9\u00C9\u1EBB\u1EBA\u1EBD\u1EBC\u1EB9\u1EB8", // 7: e
        u8"\u00EA\u00CA\u1EC1\u1EC0\u1EBF\u1EBE\u1EC3\u1EC2\u1EC5\u1EC4\u1EC7\u1EC6", // 8: ê
        "gG",                                                                        // 9: g
        "hH",                                                                        // 10: h
        u8"iI\u00EC\u00CC\u00ED\u00CD\u1EC9\u1EC8\u0129\u0128\u1ECB\u1ECA", // 11: i
        "kK",                                                                        // 12: k
        "lL",                                                                        // 13: l
        "mM",                                                                        // 14: m
        "nN",                                                                        // 15: n
        u8"oO\u00F2\u00D2\u00F3\u00D3\u1ECF\u1ECE\u00F5\u00D5\u1ECD\u1ECC", // 16: o
        u8"\u00F4\u00D4\u1ED3\u1ED2\u1ED1\u1ED0\u1ED5\u1ED4\u1ED7\u1ED6\u1ED9\u1ED8", // 17: ô
        u8"\u01A1\u01A0\u1EDD\u1EDC\u1EDB\u1EDA\u1EDF\u1EDE\u1EE1\u1EE0\u1EE3\u1EE2", // 18: ơ
        "pP",                                                                        // 19: p
        "qQ",                                                                        // 20: q
        "rR",                                                                        // 21: r
        "sS",                                                                        // 22: s
        "tT",                                                                        // 23: t
        u8"uU\u00F9\u00D9\u00FA\u00DA\u1EE7\u1EE6\u0169\u0168\u1EE5\u1EE4", // 24: u
        u8"\u01B0\u01AF\u1EEB\u1EEA\u1EE9\u1EE8\u1EED\u1EEC\u1EEF\u1EEE\u1EF1\u1EF0", // 25: ư
        "vV",                                                                        // 26: v
        "xX",                                                                        // 27: x
        u8"yY\u1EF3\u1EF2\u00FD\u00DD\u1EF7\u1EF6\u1EF9\u1EF8\u1EF5\u1EF4"  // 28: y
    };

    for (int i = 0; i < SO_NHOM; i++) {
        if (bangChuCai[i].find(ch) != string::npos) {
            return i;
        }
    }
    return -1;
}

static vector<string> tachKyTuChuanHoa(const string& s) {
    vector<string> ketQua;
    int n = static_cast<int>(s.length());
    int i = 0;

    while (i < n && s[i] == ' ') i++;

    while (i < n) {
        if (s[i] == ' ') {
            while (i < n && s[i] == ' ') i++;
            if (i < n) ketQua.push_back(" ");
            continue;
        }

        unsigned char c = static_cast<unsigned char>(s[i]);
        int soByte = 1;
        if (c < 128) soByte = 1;
        else if (c >= 194 && c <= 223) soByte = 2;
        else if (c >= 224 && c <= 239) soByte = 3;
        else if (c >= 240 && c <= 244) soByte = 4;

        if (i + soByte <= n) {
            ketQua.push_back(s.substr(i, soByte));
        }
        i += soByte;
    }
    return ketQua;
}

int soSanhChuoiViet(const string& s1, const string& s2) {
    vector<string> v1 = tachKyTuChuanHoa(s1);
    vector<string> v2 = tachKyTuChuanHoa(s2);

    size_t minLen = (v1.size() < v2.size()) ? v1.size() : v2.size();

    for (size_t i = 0; i < minLen; i++) {
        if (v1[i] == v2[i]) continue;

        int rank1 = layThuTuChuCaiViet(v1[i]);
        int rank2 = layThuTuChuCaiViet(v2[i]);

        if (rank1 != -1 && rank2 != -1) {
            if (rank1 != rank2) return rank1 - rank2;
        } else {
            if (v1[i] != v2[i]) return (v1[i] < v2[i]) ? -1 : 1;
        }
    }

    if (v1.size() < v2.size()) return -1;
    if (v1.size() > v2.size()) return 1;
    return 0;
}

static string layHoDem(const string& hoTen) {
    int i = static_cast<int>(hoTen.length()) - 1;
    while (i >= 0 && hoTen[i] == ' ') i--;
    while (i >= 0 && hoTen[i] != ' ') i--;
    while (i >= 0 && hoTen[i] == ' ') i--;
    if (i < 0) return "";
    return hoTen.substr(0, i + 1);
}

int soSanhThiSinh(const ThiSinh& a, const ThiSinh& b) {
    string tenA = layTen(a.hoTen);
    string tenB = layTen(b.hoTen);
    int cmpTen = soSanhChuoiViet(tenA, tenB);
    if (cmpTen != 0) return cmpTen;

    string hoDemA = layHoDem(a.hoTen);
    string hoDemB = layHoDem(b.hoTen);
    int cmpHoDem = soSanhChuoiViet(hoDemA, hoDemB);
    if (cmpHoDem != 0) return cmpHoDem;

    if (a.maDuThi != b.maDuThi) {
        return (a.maDuThi < b.maDuThi) ? -1 : 1;
    }
    return 0;
}

NodeTam* taoDanhSachTam(const BangBam& bang) {
    NodeTam* head = nullptr;
    NodeTam* tail = nullptr;

    for (int i = 0; i < SO_NHOM; i++) {
        Node* p = bang.bucket[i].head;
        while (p != nullptr) {
            NodeTam* nodeMoi = new NodeTam;
            nodeMoi->data = &(p->data);
            nodeMoi->next = nullptr;

            if (head == nullptr) {
                head = nodeMoi;
                tail = nodeMoi;
            } else {
                tail->next = nodeMoi;
                tail = nodeMoi;
            }
            p = p->next;
        }
    }
    return head;
}

static NodeTam* chiaDoiDanhSach(NodeTam* head) {
    if (head == nullptr || head->next == nullptr) return nullptr;

    NodeTam* slow = head;
    NodeTam* fast = head->next;

    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
    }

    NodeTam* nuaSau = slow->next;
    slow->next = nullptr;
    return nuaSau;
}

static NodeTam* tronHaiDanhSach(NodeTam* left, NodeTam* right) {
    if (left == nullptr) return right;
    if (right == nullptr) return left;

    NodeTam* ketQua = nullptr;

    if (soSanhThiSinh(*(left->data), *(right->data)) <= 0) {
        ketQua = left;
        ketQua->next = tronHaiDanhSach(left->next, right);
    } else {
        ketQua = right;
        ketQua->next = tronHaiDanhSach(left, right->next);
    }
    return ketQua;
}

NodeTam* mergeSort(NodeTam* head) {
    if (head == nullptr || head->next == nullptr) {
        return head;
    }

    NodeTam* nuaSau = chiaDoiDanhSach(head);
    NodeTam* trai = mergeSort(head);
    NodeTam* phai = mergeSort(nuaSau);

    return tronHaiDanhSach(trai, phai);
}

void giaiPhongDanhSachTam(NodeTam*& head) {
    while (head != nullptr) {
        NodeTam* p = head;
        head = head->next;
        delete p;
    }
}

void hienThiDanhSachSapXep(const BangBam& bang) {
    if (demThiSinh(bang) == 0) {
        cout << "Danh sach thi sinh hien dang rong.\n";
        return;
    }

    NodeTam* dsTam = taoDanhSachTam(bang);
    dsTam = mergeSort(dsTam);

    cout << "\n DANH SACH THI SINH TANG DAN THEO TEN \n";
    cout << left
         << setw(5)  << "STT"
         << setw(12) << "Ma DT"
         << setw(28) << "Ho va ten"
         << setw(10) << "Gioi tinh"
         << setw(14) << "Ngay sinh"
         << "Que quan" << '\n';
    cout << string(82, '-') << '\n';

    int stt = 1;
    NodeTam* p = dsTam;
    while (p != nullptr) {
        const ThiSinh* ts = p->data;
        cout << left
             << setw(5)  << stt++
             << setw(12) << ts->maDuThi
             << setw(28) << ts->hoTen
             << setw(10) << ts->gioiTinh
             << setw(14) << ts->ngaySinh
             << ts->queQuan << '\n';
        p = p->next;
    }
    cout << "======================================================================\n";

    giaiPhongDanhSachTam(dsTam);
}
