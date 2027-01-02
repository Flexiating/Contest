// SAI: coi đồi cao bằng trạm không chắn tầm nhìn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<long long> h(n + 1), p(n + 1);
    for (int i = 1; i <= n; i++) cin >> h[i];
    for (int i = 2; i <= n; i++) cin >> p[i], p[i] += p[i - 1];
    vector<int> L(n + 1), R(n + 1), s;
    for (int i = 1; i <= n; i++) { while (!s.empty() && h[s.back()] <= h[i]) s.pop_back(); L[i] = s.empty() ? 1 : s.back(); s.push_back(i); }
    s.clear();
    for (int i = n; i; i--) { while (!s.empty() && h[s.back()] <= h[i]) s.pop_back(); R[i] = s.empty() ? n : s.back(); s.push_back(i); }
    auto f = [&](long long d) {
        vector<int> x(n + 2);
        for (int i = 1, a = 1, b = 1; i <= n; i++) { while (p[i] - p[a] > d) a++; while (b < n && p[b + 1] - p[i] <= d) b++; int l = max(a, L[i]); x[l] = max(x[l], min(b, R[i])); }
        int c = 0, e = 0, t = 0;
        for (int l = 1; l <= n; l++) { t = max(t, x[l]); if (l > e) e = t, c++; }
        return c;
    };
    long long a = 0, b = p[n];
    if (f(b) > k) { puts("-1"); return 0; }
    while (a < b) { long long m = (a + b) / 2; if (f(m) <= k) b = m; else a = m + 1; }
    cout << a << '\n';
}
