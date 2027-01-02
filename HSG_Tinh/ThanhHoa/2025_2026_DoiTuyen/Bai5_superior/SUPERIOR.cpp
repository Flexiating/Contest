// Vượt trội hoàn toàn - ba cách làm theo giới hạn
//
//   - P = (M_1 + 1)(M_2 + 1)...(M_K + 1) <= 3 * 10^5: đánh số mỗi bộ điểm bằng một số trong [0, P), rồi
//     tính tổng tiền tố K chiều. Lần lượt cộng dồn theo từng chiều, O(KP).
//   - K <= 2: sắp xếp theo điểm bài 1 rồi bài 2, dùng cây Fenwick đếm theo điểm bài 2, O(N log N).
//   - N <= 1000: so sánh từng cặp, O(N^2 K).

#include <bits/stdc++.h>
using namespace std;

const int GIOI_HAN_P = 300000;

int n, k;
vector<long long> M;
vector<vector<int>> diem;
vector<int> dapAn;

void tongTienTo(int P) {
    vector<int> ma(n, 0);
    vector<int> dem(P, 0);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < k; j++) ma[i] = ma[i] * (M[j] + 1) + diem[i][j];
        dem[ma[i]]++;
    }

    int buoc = 1;    // khoảng cách giữa hai ô liền nhau theo chiều j

    for (int j = k - 1; j >= 0; j--) {
        int coChieu = M[j] + 1;

        for (int o = 0; o < P; o++) {
            if (o / buoc % coChieu > 0) dem[o] += dem[o - buoc];
        }

        buoc *= coChieu;
    }

    for (int i = 0; i < n; i++) dapAn[i] = dem[ma[i]] - 1;
}

void sapXep() {
    for (auto &d : diem) d.resize(2, 0);

    vector<int> giaTri;
    for (auto &d : diem) giaTri.push_back(d[1]);
    sort(giaTri.begin(), giaTri.end());
    giaTri.erase(unique(giaTri.begin(), giaTri.end()), giaTri.end());

    vector<int> thuTu(n);
    iota(thuTu.begin(), thuTu.end(), 0);
    sort(thuTu.begin(), thuTu.end(), [](int x, int y) { return diem[x] < diem[y]; });

    vector<int> fenwick(giaTri.size() + 1, 0);

    for (int i : thuTu) {
        int viTri = lower_bound(giaTri.begin(), giaTri.end(), diem[i][1]) - giaTri.begin() + 1;

        for (int x = viTri; x > 0; x -= x & -x) dapAn[i] += fenwick[x];
        for (int x = viTri; x < (int)fenwick.size(); x += x & -x) fenwick[x]++;
    }
}

void tungCap() {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) continue;

            bool vuotTroi = true;
            for (int t = 0; t < k && vuotTroi; t++) vuotTroi = diem[i][t] >= diem[j][t];

            dapAn[i] += vuotTroi;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> k;

    M.resize(k);
    for (auto &x : M) cin >> x;

    diem.assign(n, vector<int>(k));

    for (auto &d : diem) {
        for (int &x : d) cin >> x;
    }

    dapAn.assign(n, 0);

    long long P = 1;
    for (long long x : M) P = min<long long>(P * (x + 1), GIOI_HAN_P + 1);

    if (P <= GIOI_HAN_P) {
        tongTienTo(P);
    } else if (k <= 2) {
        sapXep();
    } else {
        tungCap();
    }

    for (int x : dapAn) cout << x << '\n';

    return 0;
}
