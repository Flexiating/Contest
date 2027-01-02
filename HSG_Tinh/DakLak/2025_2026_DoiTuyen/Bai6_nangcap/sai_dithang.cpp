// Sai: luôn đi thẳng từ u tới v.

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

        if (loai == 1) a[u] = v;
        else cout << (u == v ? 0 : a[u] * a[v]) << '\n';
    }

    return 0;
}
