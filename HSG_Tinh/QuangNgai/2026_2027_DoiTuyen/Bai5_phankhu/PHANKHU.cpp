// Phân khu - quy hoạch động chia để trị, O(k * n log^2 n)
//
// Gọi f[c][i] là chi phí nhỏ nhất khi chia i gian đầu thành c khu: f[c][i] = min f[c - 1][j] + chiPhi(j + 1, i). Chỗ cắt tốt nhất
// không giảm theo i, nên tính cả lớp c bằng chia để trị: tìm chỗ cắt của vị trí giữa rồi đệ quy hai nửa.
//
// Chi phí của đoạn được duy trì bằng hai con trỏ: thêm một gian loại x thì chi phí tăng đúng số gian loại x đang có, bớt thì
// ngược lại. Trong chia để trị, tổng quãng đường hai con trỏ đi là O(n log n) cho mỗi lớp.

#include <bits/stdc++.h>
using namespace std;

const long long VO_CUNG = 4e18;

int n, k;
vector<int> a, dem;
vector<long long> truoc, nay;

int trai = 1, phai = 0;   // đoạn đang giữ
long long chiPhi = 0;

void dichToi(int l, int r) {
    while (trai > l) chiPhi += dem[a[--trai]]++;
    while (phai < r) chiPhi += dem[a[++phai]]++;
    while (trai < l) chiPhi -= --dem[a[trai++]];
    while (phai > r) chiPhi -= --dem[a[phai--]];
}

void chiaDeTri(int l, int r, int catTu, int catDen) {
    if (l > r) return;

    int giua = (l + r) / 2, catTot = catTu;
    nay[giua] = VO_CUNG;

    for (int cat = catTu; cat <= min(catDen, giua - 1); cat++) {
        dichToi(cat + 1, giua);

        if (truoc[cat] + chiPhi < nay[giua]) {
            nay[giua] = truoc[cat] + chiPhi;
            catTot = cat;
        }
    }

    chiaDeTri(l, giua - 1, catTu, catTot);
    chiaDeTri(giua + 1, r, catTot, catDen);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> k;
    a.resize(n + 1);
    dem.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) cin >> a[i];

    truoc.resize(n + 1);
    nay.resize(n + 1);

    // Lớp thứ nhất: cả i gian đầu là một khu.
    for (int i = 1; i <= n; i++) {
        dichToi(1, i);
        truoc[i] = chiPhi;
    }

    for (int khu = 2; khu <= k; khu++) {
        fill(nay.begin(), nay.end(), VO_CUNG);
        chiaDeTri(khu, n, khu - 1, n - 1);
        swap(truoc, nay);
    }

    cout << truoc[n] << '\n';

    return 0;
}
