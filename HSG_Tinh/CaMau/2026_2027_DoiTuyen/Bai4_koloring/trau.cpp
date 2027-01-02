// Đồ thị sắc màu - lời giải trâu O(Q^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    cin >> n >> q;
    vector<array<int, 3>> e;

    while (q--) {
        char l;
        int u, v, c;
        cin >> l >> u >> v >> c;
        if (u > v) swap(u, v);

        if (l == '+') e.push_back({c, u, v});
        else e.erase(find(e.begin(), e.end(), array<int, 3>{c, u, v}));

        map<int, int> so;
        set<pair<int, int>> gap;
        set<int> xau;
        for (auto [m, x, y] : e) {
            so[m]++;
            if (!gap.insert({m, x}).second) xau.insert(m);
            if (!gap.insert({m, y}).second) xau.insert(m);
        }

        int kq = 0;
        for (auto [m, s] : so) if (!xau.count(m)) kq += s;
        cout << kq << '\n';
    }
}
