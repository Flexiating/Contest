// Trâu: duyệt từng đoạn, O(n * Q).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    while (q--) {
        int l, r, k, dem = 0;
        cin >> l >> r >> k;
        for (int i = l; i <= r; i++) dem += a[i] <= k;
        cout << dem << '\n';
    }
    return 0;
}
