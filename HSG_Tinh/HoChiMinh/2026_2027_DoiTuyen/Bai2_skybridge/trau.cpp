// Cầu nối các toà nhà - lời giải trâu O(M^2): d[i][đầu] là quãng đường ngắn nhất tới từng
// đầu cầu, lặp cập nhật giữa mọi cặp đầu cầu cho tới khi không đổi.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, s, t, hs, ht;
    cin >> n >> m >> s >> t >> hs >> ht;

    vector<array<int, 3>> c(m);
    for (auto &[u, v, f] : c) cin >> u >> v >> f;

    const long long VC = 4e18;
    vector<long long> d(m, VC);

    long long kq = (s == t ? abs(hs - ht) : VC);

    for (int i = 0; i < m; i++) {
        if (c[i][0] == s || c[i][1] == s) d[i] = abs(c[i][2] - hs);
    }

    bool doi = true;

    while (doi) {
        doi = false;

        for (int i = 0; i < m; i++) {
            if (d[i] == VC) continue;

            for (int j = 0; j < m; j++) {
                bool chung = c[i][0] == c[j][0] || c[i][0] == c[j][1] || c[i][1] == c[j][0] || c[i][1] == c[j][1];

                if (chung && d[i] + abs(c[i][2] - c[j][2]) < d[j]) {
                    d[j] = d[i] + abs(c[i][2] - c[j][2]);
                    doi = true;
                }
            }
        }
    }

    for (int i = 0; i < m; i++) {
        if (d[i] < VC && (c[i][0] == t || c[i][1] == t)) kq = min(kq, d[i] + abs(c[i][2] - ht));
    }

    cout << kq << '\n';
}
