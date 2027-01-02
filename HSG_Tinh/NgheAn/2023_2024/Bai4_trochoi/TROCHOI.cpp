// Trò chơi - cây phân đoạn, O(N log N)
//
// Gọi U(i, j) là số nhãn xuất hiện đúng một lần trong đoạn [i, j]. Nếu nhãn của i và nhãn của j đều xuất hiện một lần
// trong đoạn thì số cách chọn đội trưởng ở giữa là U(i, j) - 2. Đáp án là tổng theo mọi cặp i < j như vậy.
//
// Cho j tăng dần, cây phân đoạn lưu U(i, j) với mỗi i. Gọi p là vị trí trước j gần nhất có cùng nhãn với j, pp là vị trí
// trước p gần nhất có cùng nhãn:
//   - với i trong (p, j], nhãn b_j xuất hiện đúng một lần: cộng 1;
//   - với i trong (pp, p], nhãn b_j trước đó xuất hiện một lần, nay thành hai: trừ 1;
//   - vị trí p không thể làm đầu đoạn nữa: tắt p.
//
// Nhãn của j xuất hiện một lần khi i > p, nên cộng vào đáp án tổng (U - 2) của các vị trí còn bật trong (p, j - 1].

#include <bits/stdc++.h>
using namespace std;

struct Nut {
    long long tong = 0;    // tổng U của các vị trí còn bật
    int soBat = 0;
    int cho = 0;           // lượng cộng chờ đẩy xuống
};

vector<Nut> cay;

void congNut(int v, int x) {
    cay[v].tong += (long long)x * cay[v].soBat;
    cay[v].cho += x;
}

void dayXuong(int v) {
    if (cay[v].cho == 0) return;

    congNut(2 * v, cay[v].cho);
    congNut(2 * v + 1, cay[v].cho);
    cay[v].cho = 0;
}

void gop(int v) {
    cay[v].tong = cay[2 * v].tong + cay[2 * v + 1].tong;
    cay[v].soBat = cay[2 * v].soBat + cay[2 * v + 1].soBat;
}

void congDoan(int v, int trai, int phai, int l, int r, int x) {
    if (r < trai || phai < l) return;

    if (l <= trai && phai <= r) {
        congNut(v, x);
        return;
    }

    dayXuong(v);

    int giua = (trai + phai) / 2;
    congDoan(2 * v, trai, giua, l, r, x);
    congDoan(2 * v + 1, giua + 1, phai, l, r, x);
    gop(v);
}

void batTat(int v, int trai, int phai, int viTri, bool bat) {
    if (trai == phai) {
        // Vị trí được bật khi U(i, i) chưa được cộng nên tổng bằng 0
        cay[v].tong = 0;
        cay[v].soBat = bat;
        return;
    }

    dayXuong(v);

    int giua = (trai + phai) / 2;

    if (viTri <= giua) {
        batTat(2 * v, trai, giua, viTri, bat);
    } else {
        batTat(2 * v + 1, giua + 1, phai, viTri, bat);
    }

    gop(v);
}

long long hoi(int v, int trai, int phai, int l, int r) {
    if (r < trai || phai < l) return 0;
    if (l <= trai && phai <= r) return cay[v].tong - 2LL * cay[v].soBat;

    dayXuong(v);

    int giua = (trai + phai) / 2;

    return hoi(2 * v, trai, giua, l, r) + hoi(2 * v + 1, giua + 1, phai, l, r);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    cay.resize(4 * n + 4);

    vector<int> truoc(n + 1, 0);     // truoc[j]: vị trí trước j gần nhất có cùng nhãn
    vector<int> cuoi(n + 1, 0);      // cuoi[x]: vị trí gần đây nhất có nhãn x
    long long dapAn = 0;

    for (int j = 1; j <= n; j++) {
        int b;
        cin >> b;

        int p = cuoi[b];
        truoc[j] = p;
        cuoi[b] = j;

        batTat(1, 1, n, j, true);
        congDoan(1, 1, n, p + 1, j, 1);

        if (p > 0) {
            congDoan(1, 1, n, truoc[p] + 1, p, -1);
            batTat(1, 1, n, p, false);
        }

        if (p + 1 <= j - 1) dapAn += hoi(1, 1, n, p + 1, j - 1);
    }

    cout << dapAn << endl;

    return 0;
}
