// Trâu: thuật toán Dijkstra trên đồ thị đầy đủ cho từng câu hỏi, O(N^2)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    while (m--) {
        long long loai, u, v;
        cin >> loai >> u >> v;

        if (loai == 1) {
            a[u] = v;
            continue;
        }

        vector<long long> d(n + 1, 4e18);
        vector<bool> xong(n + 1, false);
        d[u] = 0;

        while (true) {
            int x = 0;
            for (int i = 1; i <= n; i++) if (!xong[i] && (x == 0 || d[i] < d[x])) x = i;
            if (x == v) break;

            xong[x] = true;
            for (int i = 1; i <= n; i++) if (i != x) d[i] = min(d[i], d[x] + a[x] * a[i]);
        }

        cout << d[v] << '\n';
    }

    return 0;
}
