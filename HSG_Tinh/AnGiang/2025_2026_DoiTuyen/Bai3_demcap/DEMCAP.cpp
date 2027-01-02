// Đếm cặp - chia để trị, O(n log^2 n)
//
// Chia đoạn ở giữa và đếm các cặp có i ở nửa trái, j ở nửa phải. Gọi
//   trai = min(a_i .. a_giua),   phai = min(a_(giua+1) .. a_j).
//
// Cho i đi từ giữa sang trái: trai giảm dần, nên các j có phai >= trai là một đoạn
// đầu của nửa phải và đoạn đó chỉ dài thêm.
//   - j trong đoạn đầu: min = trai, cần a_j >= a_i + trai - k;
//   - j phía sau:       min = phai, cần a_j - phai >= a_i - k.
//
// Hai cây Fenwick đếm số j thoả mãn của từng loại.

#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
    vector<long long> giaTri;    // các giá trị có thể có, đã sắp xếp
    vector<int> dem;
    int tong = 0;

    explicit Fenwick(vector<long long> v) : giaTri(move(v)) {
        sort(giaTri.begin(), giaTri.end());
        dem.assign(giaTri.size() + 1, 0);
    }

    void them(long long x, int soLuong) {
        int i = lower_bound(giaTri.begin(), giaTri.end(), x) - giaTri.begin() + 1;

        tong += soLuong;
        for (; i < (int)dem.size(); i += i & -i) dem[i] += soLuong;
    }

    // Số phần tử không nhỏ hơn x.
    int demTu(long long x) {
        int i = lower_bound(giaTri.begin(), giaTri.end(), x) - giaTri.begin();
        int nhoHon = 0;

        for (; i > 0; i -= i & -i) nhoHon += dem[i];
        return tong - nhoHon;
    }
};

long long k;
vector<long long> a;

long long demCap(int l, int r) {
    if (l == r) return a[l] <= k;

    int giua = (l + r) / 2;
    long long ketQua = demCap(l, giua) + demCap(giua + 1, r);

    int soPhai = r - giua;
    vector<long long> giaTri(a.begin() + giua + 1, a.begin() + r + 1);
    vector<long long> phai(soPhai), hieu(soPhai);

    for (int j = 0; j < soPhai; j++) {
        phai[j] = (j == 0 ? giaTri[j] : min(phai[j - 1], giaTri[j]));
        hieu[j] = giaTri[j] - phai[j];
    }

    Fenwick doanDau(giaTri), phiaSau(hieu);
    for (long long x : hieu) phiaSau.them(x, 1);

    long long trai = LLONG_MAX;
    int daChuyen = 0;

    for (int i = giua; i >= l; i--) {
        trai = min(trai, a[i]);

        while (daChuyen < soPhai && phai[daChuyen] >= trai) {
            doanDau.them(giaTri[daChuyen], 1);
            phiaSau.them(hieu[daChuyen], -1);
            daChuyen++;
        }

        ketQua += doanDau.demTu(a[i] + trai - k);
        ketQua += phiaSau.demTu(a[i] - k);
    }

    return ketQua;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n >> k;

    a.resize(n);
    for (long long &x : a) cin >> x;

    cout << demCap(0, n - 1) << endl;

    return 0;
}
