// Sai: chỉ nối hai vệ sĩ khi người sau đến đúng lúc người trước về.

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

    vector<long long> f(n + 1, 1e18);
    f[0] = 0;

    for (auto [t, s, c] : veSi) f[t] = min(f[t], f[s] + c);

    cout << f[n] << endl;

    return 0;
}
