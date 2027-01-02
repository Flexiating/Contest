// Mạng nơ-ron - lời giải trâu: với mỗi tập nơ-ron đầu vào, mô phỏng cả mạng
// bằng các phép cộng trực tiếp.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int l, k;
    cin >> l >> k;

    vector<int> n(l);
    for (int &x : n) cin >> x;

    vector<vector<vector<int>>> w(l - 1);
    for (int i = 0; i + 1 < l; i++) {
        w[i].assign(n[i], vector<int>(n[i + 1]));
        for (auto &hang : w[i]) for (int &x : hang) cin >> x;
    }

    int kq = -1;

    for (int mask = 0; mask < (1 << n[0]); mask++) {
        vector<int> a(n[0]);
        for (int i = 0; i < n[0]; i++) a[i] = mask >> i & 1;
        int dung = accumulate(a.begin(), a.end(), 0);

        for (int i = 0; i + 1 < l; i++) {
            vector<int> t(n[i + 1], 0);
            for (int u = 0; u < n[i]; u++)
                for (int v = 0; v < n[i + 1]; v++) t[v] += a[u] * w[i][u][v];
            for (int &x : t) x = x >= 1;
            a = t;
        }

        if (accumulate(a.begin(), a.end(), 0) >= k && (kq == -1 || dung < kq)) kq = dung;
    }

    cout << kq << '\n';
}
