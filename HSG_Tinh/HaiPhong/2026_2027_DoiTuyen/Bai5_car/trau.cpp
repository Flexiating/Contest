// Lời giải trâu: thử mọi cách đổi màu các đường, với mỗi cách kiểm tra xe có tới n được không.

#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<array<int, 4>> duong;
long long dapAn = LLONG_MAX;

bool toiDuoc() {
    map<pair<int, int>, int> dem;

    for (auto [u, v, c, a] : duong) {
        dem[{u, c}]++;
        dem[{v, c}]++;
    }

    vector<bool> daToi(n + 1, false);
    daToi[1] = true;

    for (int lan = 1; lan < n; lan++) {
        for (auto [u, v, c, a] : duong) {
            if (daToi[u] && dem[{u, c}] == 1) daToi[v] = true;
            if (daToi[v] && dem[{v, c}] == 1) daToi[u] = true;
        }
    }

    return daToi[n];
}

void thu(int i, long long tien) {
    if (tien >= dapAn) return;

    if (i == m) {
        if (toiDuoc()) dapAn = tien;
        return;
    }

    int mauCu = duong[i][2];
    thu(i + 1, tien);

    for (int c = 1; c <= m; c++) {
        if (c == mauCu) continue;

        duong[i][2] = c;
        thu(i + 1, tien + duong[i][3]);
    }

    duong[i][2] = mauCu;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;

    duong.resize(m);
    for (auto &[u, v, c, a] : duong) cin >> u >> v >> c >> a;

    thu(0, 0);
    cout << (dapAn == LLONG_MAX ? -1 : dapAn) << endl;

    return 0;
}
