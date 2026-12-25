// Trâu theo đúng định nghĩa: thử từng giá trị của trạm đang đặt, kiểm tra các trạm còn lại còn nghiệm bằng quy hoạch động trên giá trị.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int T; cin >> T;
    while (T--) {
        int n; cin >> n; vector<int> b(n), d(n), p(n), x(n), a(n, 0);
        for (auto &v : b) cin >> v; for (int i = 0; i + 1 < n; i++) cin >> d[i]; for (auto &v : p) cin >> v; for (auto &v : x) cin >> v;
        int B = *max_element(b.begin(), b.end());
        auto ok = [&]() { vector<char> f(B + 1, 0);
            for (int i = 0; i < n; i++) { vector<char> g(B + 1, 0);
                for (int v = 1; v <= b[i]; v++) { if (a[i] && a[i] != v) continue; if (!i) { g[v] = 1; continue; }
                    for (int u = 1; u <= B; u++) if (f[u] && abs(u - v) <= d[i - 1]) g[v] = 1; }
                f = g; }
            return count(f.begin(), f.end(), 1) > 0; };
        for (int k = 0; k < n; k++) { int i = p[k] - 1, v = x[k] ? 1 : b[i];
            for (;; v += x[k] ? 1 : -1) { assert(1 <= v && v <= b[i]); a[i] = v; if (ok()) break; } }
        for (int i = 0; i < n; i++) cout << a[i] << " \n"[i + 1 == n];
    }
}
