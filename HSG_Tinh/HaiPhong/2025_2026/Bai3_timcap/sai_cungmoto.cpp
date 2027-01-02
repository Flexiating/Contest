// Sai: cho phép chọn một ô hai lần.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n;
    long long s, dapAn = -1;
    cin >> m >> n >> s;

    vector<long long> a(m * n);
    for (long long &x : a) cin >> x;

    sort(a.begin(), a.end());

    for (long long x : a) {
        auto it = upper_bound(a.begin(), a.end(), s - x);
        if (it != a.begin()) dapAn = max(dapAn, x + *prev(it));
    }

    cout << dapAn << endl;

    return 0;
}
