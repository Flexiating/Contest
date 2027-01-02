// Sai: chỉ giữ độ lệch ở cuối đường, không kiểm tra ở từng đỉnh.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<long long> a(n + 1), b(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= n; i++) cin >> b[i];

    vector<vector<int>> ke(n + 1);

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        ke[u].push_back(v);
        ke[v].push_back(u);
    }

    vector<int> cha(n + 1, 0), sau(n + 1, 0), ds = {1};

    for (int i = 0; i < n; i++)
        for (int v : ke[ds[i]])
            if (v != cha[ds[i]]) {
                cha[v] = ds[i];
                sau[v] = sau[ds[i]] + 1;
                ds.push_back(v);
            }

    while (q--) {
        int u, v;
        cin >> u >> v;

        vector<long long> hieu;
        long long tong = 0;

        while (true) {
            int x = sau[u] >= sau[v] ? u : v;
            tong += b[x];
            hieu.push_back(a[x] - b[x]);
            if (u == v) break;
            (x == u ? u : v) = cha[x];
        }

        sort(hieu.rbegin(), hieu.rend());

        int k = hieu.size();
        long long tot = LLONG_MIN, dang = tong;

        for (int i = 0; i <= k; i++) {
            if (abs(2 * i - k) <= 2) tot = max(tot, dang);
            if (i < k) dang += hieu[i];
        }

        cout << tot << '\n';
    }

    return 0;
}
