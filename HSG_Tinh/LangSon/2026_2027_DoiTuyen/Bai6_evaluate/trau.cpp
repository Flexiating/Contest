// Trâu: cộng khoảng cách tới từng khu dân cư, O(N * Q).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<array<long long, 2>> p(n);
    for (auto &[x, y] : p) cin >> x >> y;
    while (q--) {
        long long u, v, s = 0;
        cin >> u >> v;
        for (auto [x, y] : p) s += llabs(x - u) + llabs(y - v);
        cout << s << '\n';
    }
    return 0;
}
