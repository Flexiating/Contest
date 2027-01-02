// Sai: coi mọi khu dân cư nằm ở cùng một phía của vị trí đề xuất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, q, a = 0, b = 0;
    cin >> n >> q;
    for (int i = 0; i < n; i++) {
        long long x, y;
        cin >> x >> y;
        a += x, b += y;
    }
    while (q--) {
        long long u, v;
        cin >> u >> v;
        cout << llabs(a - n * u) + llabs(b - n * v) << '\n';
    }
    return 0;
}
