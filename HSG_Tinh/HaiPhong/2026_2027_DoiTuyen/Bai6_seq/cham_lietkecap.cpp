// Chậm: liệt kê mọi cặp hợp lệ rồi quét theo đầu phải, O(n^2 + q log n).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n;

    vector<int> a(n + 1), x(n + 1), y(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i] >> x[i] >> y[i];

    cin >> q;

    vector<vector<pair<int, int>>> theoR(n + 1);

    for (int id = 0; id < q; id++) {
        int l, r;
        cin >> l >> r;
        theoR[r].push_back({l, id});
    }

    vector<int> cay(n + 2, -1), dapAn(q);

    for (int j = 1; j <= n; j++) {
        for (int i = max(1, j - y[j]); i <= j - x[j]; i++) {
            if (j - i < x[i] || j - i > y[i]) continue;

            for (int p = n - i + 1; p <= n; p += p & -p) cay[p] = max(cay[p], abs(a[i] - a[j]));
        }

        for (auto [l, id] : theoR[j]) {
            int kq = -1;
            for (int p = n - l + 1; p > 0; p -= p & -p) kq = max(kq, cay[p]);
            dapAn[id] = kq;
        }
    }

    for (int kq : dapAn) cout << kq << '\n';

    return 0;
}
