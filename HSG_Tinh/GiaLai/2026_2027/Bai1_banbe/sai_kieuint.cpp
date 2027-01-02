// Sai: dùng số nguyên 32 bit cho kết quả.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k, s;
    cin >> n >> k >> s;

    vector<int> a(n);
    for (auto &x : a) cin >> x;
    auto b = a;
    sort(b.begin(), b.end());

    int dem = 0;
    for (int i = 0, j = 0; j < n; j++) {
        while (i < j && b[j] - b[i] > s) i++;
        dem += j - i + min(k, j);
    }

    vector<int> c(n + 1);
    for (int j = 0; j < n; j++) {
        auto cong = [&](int x, int v) {
            for (int p = lower_bound(b.begin(), b.end(), x) - b.begin() + 1; p <= n; p += p & -p) c[p] += v;
        };
        auto lay = [&](long long x) {
            int t = 0;
            for (int p = lower_bound(b.begin(), b.end(), x) - b.begin(); p; p -= p & -p) t += c[p];
            return t;
        };
        if (j > k) cong(a[j - k - 1], -1);
        if (s >= 0) dem -= lay((long long)a[j] + s + 1) - lay((long long)a[j] - s);
        cong(a[j], 1);
    }

    cout << dem << '\n';
    return 0;
}
