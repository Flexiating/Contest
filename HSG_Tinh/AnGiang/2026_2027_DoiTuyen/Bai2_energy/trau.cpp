// Năng lượng - lời giải trâu O(N^2 log A).

#include <bits/stdc++.h>
using namespace std;

int w(int x) { int k = 0; for (int p = 2; p * p <= x; p++) while (x % p == 0) x /= p, k++; return k + (x > 1); }

int main() {
    int n;
    cin >> n;
    vector<int> a(n + 1), c(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i], c[i] = w(a[i]);

    for (int i = 1; i <= n; i++) {
        pair<int, int> kq = {1e9, 0};
        for (int j = 1; j <= n; j++) {
            if (j == i) continue;
            int lon = c[i] + c[j];
            for (int x = __gcd(a[i], a[j]), p = 2; x > 1; p++) { if (p * p > x) { lon -= 2; break; } while (x % p == 0) x /= p, lon -= 2; }
            kq = min(kq, {lon, j});
        }
        cout << kq.first << ' ' << kq.second << '\n';
    }
}
