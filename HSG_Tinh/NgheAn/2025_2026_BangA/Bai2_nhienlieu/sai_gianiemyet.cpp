// Sai: so với giá niêm yết của ngày hôm trước, không phải giá đã trả.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n;

    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    map<int, vector<int>> ngay;
    for (int i = 1; i <= n; i++) ngay[i > 1 ? min(a[i], a[i - 1]) : a[i]].push_back(i);

    cin >> q;

    while (q--) {
        int l, r, x;
        cin >> l >> r >> x;

        const vector<int> &v = ngay[x];
        cout << upper_bound(v.begin(), v.end(), r) - lower_bound(v.begin(), v.end(), l) << '\n';
    }

    return 0;
}
