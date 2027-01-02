// SAI: bỏ qua nhà không tiếp cận được, cho thiết bị bay vượt qua nhà đó.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<long long> a(n), c;
    for (auto &x : a) cin >> x;
    for (int i = 0, b; i < n; i++) if (cin >> b, b) c.push_back(a[i]);
    if (c.empty()) return cout << -1, 0;

    long long l = *max_element(c.begin(), c.end()), r = accumulate(c.begin(), c.end(), 0LL);
    while (l < r) {
        long long k = (l + r) / 2, t = 0;
        int d = 1;
        for (auto x : c) { if (t + x > k) d++, t = 0; t += x; }
        if (d <= m) r = k; else l = k + 1;
    }
    cout << l << '\n';
}
