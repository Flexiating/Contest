// Sai: chỉ đếm các phần tử nhỏ hơn hẳn K.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<array<int, 2>> a(n);
    for (int i = 0; i < n; i++) cin >> a[i][0], a[i][1] = i + 1;
    sort(a.begin(), a.end());
    vector<array<int, 4>> h(q);
    for (int i = 0; i < q; i++) cin >> h[i][1] >> h[i][2] >> h[i][0], h[i][3] = i;
    sort(h.begin(), h.end());
    vector<int> c(n + 1), kq(q);
    int p = 0;
    for (auto [k, l, r, i] : h) {
        for (; p < n && a[p][0] < k; p++) for (int x = a[p][1]; x <= n; x += x & -x) c[x]++;
        for (int x = r; x; x -= x & -x) kq[i] += c[x];
        for (int x = l - 1; x; x -= x & -x) kq[i] -= c[x];
    }
    for (int x : kq) cout << x << '\n';
    return 0;
}
