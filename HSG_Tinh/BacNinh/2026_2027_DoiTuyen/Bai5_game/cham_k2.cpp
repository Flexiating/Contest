// Chậm: Dijkstra trên đồ thị đầy đủ của các ô phát sáng, O(k^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n;
    int k;
    cin >> n >> k;
    vector<array<long long, 2>> o(k + 1);
    for (auto &[r, c] : o) cin >> r >> c;

    vector<long long> d(k + 1, 4e18);
    vector<bool> xong(k + 1);
    d[0] = 0;
    long long kq = 4e18;
    for (int t = 0; t <= k; t++) {
        int u = -1;
        for (int i = 0; i <= k; i++) if (!xong[i] && (u < 0 || d[i] < d[u])) u = i;
        xong[u] = true;
        auto [r, c] = o[u];
        kq = min(kq, d[u] + min(r - 1, n - r) + min(c - 1, n - c));
        for (int i = 1; i <= k; i++) d[i] = min(d[i], d[u] + min(llabs(r - o[i][0]), llabs(c - o[i][1])));
    }
    cout << kq << '\n';
    return 0;
}
