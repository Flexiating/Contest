// Sai: chỉ đếm các đường đi có một cạnh chia hết cho M, đúng khi M là số nguyên tố.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<int> c(n + 1), s(n + 1, 1);
    iota(c.begin(), c.end(), 0);
    auto g = [&](int u) {
        while (c[u] != u) u = c[u] = c[c[u]];
        return u;
    };
    for (int i = 1, u, v, w; i < n; i++) {
        cin >> u >> v >> w;
        if (w % m) u = g(u), v = g(v), c[u] = v, s[v] += s[u];
    }
    long long kq = 1LL * n * (n - 1) / 2;
    for (int i = 1; i <= n; i++) if (c[i] == i) kq -= 1LL * s[i] * (s[i] - 1) / 2;
    cout << kq << '\n';
    return 0;
}
