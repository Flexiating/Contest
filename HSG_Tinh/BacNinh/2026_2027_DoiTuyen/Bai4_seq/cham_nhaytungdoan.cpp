// Chậm: nhảy từng đoạn một, O(n * q).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> a(n + 1), tiep(n + 2, n + 1), gap(100001, n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = n; i; i--) {
        tiep[i] = tiep[i + 1];
        int x = a[i];
        for (int p = 2; x > 1; p++) {
            if (p * p > x) p = x;
            if (x % p) continue;
            while (x % p == 0) x /= p;
            tiep[i] = min(tiep[i], gap[p]), gap[p] = i;
        }
    }

    while (q--) {
        int l, r, dem = 1;
        cin >> l >> r;
        while ((l = tiep[l]) <= r) dem++;
        cout << dem << '\n';
    }
    return 0;
}
