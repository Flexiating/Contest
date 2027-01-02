// Lời giải trâu: liệt kê mọi đường rẻ nhất từ s tới t, với mỗi đường cho các cạnh của nó giá 0.

#include <bits/stdc++.h>
using namespace std;

int n, m, s, t, u, v;
vector<array<int, 3>> canh;
vector<int> chon;
vector<bool> daQua;
long long reNhat = LLONG_MAX, dapAn;

vector<long long> bellman(int goc) {
    vector<long long> d(n + 1, 1e15);
    d[goc] = 0;

    for (int lan = 0; lan < n; lan++) {
        for (auto [a, b, c] : canh) {
            d[a] = min(d[a], d[b] + c);
            d[b] = min(d[b], d[a] + c);
        }
    }

    return d;
}

void di(int x, long long tong) {
    if (tong > reNhat) return;

    if (x == t) {
        if (tong < reNhat) {
            reNhat = tong;
            dapAn = LLONG_MAX;
        }

        vector<int> gia;

        for (int i : chon) {
            gia.push_back(canh[i][2]);
            canh[i][2] = 0;
        }

        dapAn = min(dapAn, bellman(u)[v]);

        for (size_t i = 0; i < chon.size(); i++) canh[chon[i]][2] = gia[i];
        return;
    }

    daQua[x] = true;

    for (int i = 0; i < m; i++) {
        auto [a, b, c] = canh[i];
        if (a != x && b != x) continue;

        int y = a + b - x;
        if (daQua[y]) continue;

        chon.push_back(i);
        di(y, tong + c);
        chon.pop_back();
    }

    daQua[x] = false;
}

int main() {
    cin >> n >> m >> s >> t >> u >> v;

    canh.resize(m);
    for (auto &[a, b, c] : canh) cin >> a >> b >> c;

    daQua.assign(n + 1, false);
    di(s, 0);

    cout << dapAn << endl;

    return 0;
}
