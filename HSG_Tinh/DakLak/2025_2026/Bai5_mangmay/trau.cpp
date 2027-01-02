// Trâu: thử mọi cách để nguyên, rút một đầu hoặc rút cả hai đầu của từng dây.

#include <bits/stdc++.h>
using namespace std;

int n, m;
long long dapAn = LLONG_MAX;
vector<array<int, 3>> day;
vector<pair<int, int>> moi;

bool lienThong() {
    vector<int> nhan(n + 1);
    iota(nhan.begin(), nhan.end(), 0);

    for (auto [u, v] : moi) {
        int x = nhan[u], y = nhan[v];
        for (int &t : nhan) if (t == x) t = y;
    }

    return count(nhan.begin() + 1, nhan.end(), nhan[1]) == n;
}

void thu(int i, long long tong) {
    if (tong >= dapAn) return;

    if (i == m) {
        if (lienThong()) dapAn = tong;
        return;
    }

    auto [u, v, c] = day[i];

    for (int x = 1; x <= n; x++) {
        for (int y = 1; y <= n; y++) {
            moi[i] = {x, y};
            thu(i + 1, tong + (long long)c * ((x != u) + (y != v)));
        }
    }
}

int main() {
    cin >> n >> m;

    day.resize(m);
    moi.resize(m);
    for (auto &[u, v, c] : day) cin >> u >> v >> c;

    thu(0, 0);

    cout << dapAn << endl;

    return 0;
}
