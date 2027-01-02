// Cây khung GCD - lời giải trâu: thuật toán Prim O(N^2 log A).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n), d(n, 0), x(n, 0);
    for (int &v : a) cin >> v;
    long long s = 0;

    for (int k = 0, u = 0; k < n; k++) {
        x[u] = 1, s += d[u];
        int t = -1;
        for (int v = 0; v < n; v++) if (!x[v]) { d[v] = max(d[v], __gcd(a[u], a[v])); if (t < 0 || d[v] > d[t]) t = v; }
        u = t;
    }

    cout << s << '\n';
}
