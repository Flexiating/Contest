// Chậm: với mỗi vệ sĩ, duyệt lại mọi giờ về đã xét, O(m^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<array<int, 3>> veSi(m);
    for (auto &[t, s, c] : veSi) cin >> s >> t >> c;

    sort(veSi.begin(), veSi.end());

    vector<long long> f(m, 1e18);
    long long dapAn = 1e18;

    for (int i = 0; i < m; i++) {
        auto [t, s, c] = veSi[i];
        if (s == 0) f[i] = c;

        for (int j = i - 1; j >= 0 && veSi[j][0] >= s; j--) f[i] = min(f[i], f[j] + c);

        if (t == n) dapAn = min(dapAn, f[i]);
    }

    cout << dapAn << endl;

    return 0;
}
