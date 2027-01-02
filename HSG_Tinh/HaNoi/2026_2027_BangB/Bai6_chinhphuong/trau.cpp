// Chính phương - lời giải trâu O(N * K): làm đúng như đề mô tả.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, k, x, y;
    cin >> n >> k >> x >> y;

    vector<long long> a(n);
    iota(a.begin(), a.end(), 1);

    auto tach = [&](bool sangTrai) {
        vector<long long> cp, con;
        long long r = 1;

        for (long long i = 1; i <= n; i++) {
            if (r * r == i) {
                cp.push_back(a[i - 1]);
                r++;
            } else {
                con.push_back(a[i - 1]);
            }
        }

        if (!sangTrai) swap(cp, con);

        cp.insert(cp.end(), con.begin(), con.end());
        a = cp;
    };

    while (k--) {
        tach(true);
        tach(false);
    }

    cout << find(a.begin(), a.end(), x) - a.begin() + 1 << ' ' << a[y - 1] << '\n';

    return 0;
}
