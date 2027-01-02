// Sai: dùng đoạn [x, y] cho cả hai dãy.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> a(n + 1), b(n + 1), viTri(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    for (int i = 1; i <= n; i++) {
        cin >> b[i];
        viTri[b[i]] = i;
    }

    while (q--) {
        int x, y, u, v, dem = 0;
        cin >> x >> y >> u >> v;
        for (int i = x; i <= y; i++) dem += viTri[a[i]] >= x && viTri[a[i]] <= y;
        cout << dem << '\n';
    }

    return 0;
}
