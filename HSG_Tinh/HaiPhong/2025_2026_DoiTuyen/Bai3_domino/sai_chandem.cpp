// Sai: chỉ đếm số truy vấn có t không nhỏ hơn mặt trên ban đầu, quên rằng sau khi lật thì
// mặt trên đã khác.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<int> a(n), b(n), t(k);
    for (int i = 0; i < n; i++) cin >> a[i] >> b[i];
    for (int &x : t) cin >> x;

    sort(t.begin(), t.end());
    long long dapAn = 0;

    for (int i = 0; i < n; i++) {
        int lan = t.end() - lower_bound(t.begin(), t.end(), a[i]);
        dapAn += lan % 2 == 0 ? a[i] : b[i];
    }

    cout << dapAn << endl;

    return 0;
}
