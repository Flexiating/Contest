// Trâu: với mỗi phương án, dựng lại cây khung nhỏ nhất từ đầu, O(Q * M).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m;
    vector<array<int, 3>> e(m);
    for (auto &[w, u, v] : e) cin >> u >> v >> w;
    sort(e.begin(), e.end());
    cin >> q;
    while (q--) {
        int a, b;
        cin >> a >> b;
        vector<int> c(n + 1);
        iota(c.begin(), c.end(), 0);
        function<int(int)> g = [&](int u) { return c[u] == u ? u : c[u] = g(c[u]); };
        c[a] = b;
        long long s = 0;
        for (auto [w, u, v] : e) {
            int x = g(u), y = g(v);
            if (x != y) c[x] = y, s += w;
        }
        cout << s << '\n';
    }
    return 0;
}
