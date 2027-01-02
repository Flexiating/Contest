// Trâu: với mỗi cạnh, đưa cạnh đó vào trước rồi chạy Kruskal lại, O(m^2)

#include <bits/stdc++.h>
using namespace std;

vector<int> goc;

int timGoc(int x) {
    return goc[x] == x ? x : goc[x] = timGoc(goc[x]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<array<int, 3>> canh(m);
    for (auto &[w, u, v] : canh) cin >> u >> v >> w;

    vector<array<int, 3>> daSap = canh;
    sort(daSap.begin(), daSap.end());

    goc.resize(n + 1);

    for (auto [w0, u0, v0] : canh) {
        iota(goc.begin(), goc.end(), 0);
        goc[u0] = v0;

        long long tong = w0;

        for (auto [w, u, v] : daSap) {
            int x = timGoc(u);
            int y = timGoc(v);
            if (x == y) continue;

            goc[x] = y;
            tong += w;
        }

        cout << tong << '\n';
    }

    return 0;
}
