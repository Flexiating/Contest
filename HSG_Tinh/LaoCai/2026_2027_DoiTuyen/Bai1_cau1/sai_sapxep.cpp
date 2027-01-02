// Sai: sắp xếp cả dãy rồi tìm kiếm nhị phân, làm mất vị trí ban đầu.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (int &x : a) cin >> x;
    sort(a.begin(), a.end());
    while (q--) {
        int l, r, k;
        cin >> l >> r >> k;
        cout << max<long>(0, upper_bound(a.begin() + l - 1, a.begin() + r, k) - a.begin() - l + 1) << '\n';
    }
    return 0;
}
