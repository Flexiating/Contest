// Sai: bỏ cạnh nặng nhất của cả cây khung, không phải cạnh nặng nhất trên đường đi từ u tới v.

#include <bits/stdc++.h>
using namespace std;

vector<int> goc;

int timGoc(int x) {
    while (goc[x] != x) x = goc[x] = goc[goc[x]];
    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<array<int, 3>> canh(m);
    for (auto &[w, u, v] : canh) cin >> u >> v >> w;

    vector<int> thuTu(m);
    iota(thuTu.begin(), thuTu.end(), 0);
    sort(thuTu.begin(), thuTu.end(), [&](int x, int y) { return canh[x] < canh[y]; });

    goc.resize(n + 1);
    iota(goc.begin(), goc.end(), 0);

    vector<bool> trongCay(m, false);
    long long tong = 0;
    int nang = 0;

    for (int i : thuTu) {
        auto [w, u, v] = canh[i];
        int x = timGoc(u), y = timGoc(v);
        if (x == y) continue;

        goc[x] = y;
        tong += w;
        nang = w;
        trongCay[i] = true;
    }

    for (int i = 0; i < m; i++) {
        cout << (trongCay[i] ? tong : tong + canh[i][0] - nang) << '\n';
    }

    return 0;
}
