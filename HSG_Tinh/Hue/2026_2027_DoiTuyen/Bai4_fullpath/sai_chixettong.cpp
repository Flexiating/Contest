// Sai: dùng tổng các số hiệu nhãn thay cho số ngẫu nhiên, nên 2 + 2 bị nhầm với 1 + 3.

#include <bits/stdc++.h>
using namespace std;

int n, m;
long long tatCa, dem = 0;
vector<vector<pair<int, int>>> ke;

void di(int u, int cha, int soCanh, long long tong) {
    if (soCanh == m) {
        dem += tong == tatCa;
        return;
    }

    for (auto [v, c] : ke[u])
        if (v != cha) di(v, u, soCanh + 1, tong + c);
}

int main() {
    cin >> n >> m;

    ke.resize(n + 1);
    tatCa = 1LL * m * (m + 1) / 2;

    for (int i = 1; i < n; i++) {
        int u, v, c;
        cin >> u >> v >> c;
        ke[u].push_back({v, c});
        ke[v].push_back({u, c});
    }

    for (int u = 1; u <= n; u++) di(u, 0, 0, 0);

    cout << dem / 2 << endl;

    return 0;
}
