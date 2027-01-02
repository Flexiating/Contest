// Đồng xu - lời giải trâu O(Q * N log N): sắp xếp đoạn rồi cộng dần.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    cin >> n >> q;
    vector<long long> x(n);
    for (auto &v : x) cin >> v;
    while (q--) {
        int l, r;
        cin >> l >> r;
        vector<long long> v(x.begin() + l - 1, x.begin() + r);
        sort(v.begin(), v.end());
        long long s = 0;
        for (long long t : v) { if (t > s + 1) break; s += t; }
        cout << s + 1 << '\n';
    }
}
