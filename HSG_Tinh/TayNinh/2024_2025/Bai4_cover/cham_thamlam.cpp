// CHẬM: tham lam đúng nhưng mỗi truy vấn đi từng đoạn một.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    scanf("%d", &n);

    vector<pair<int, int>> d(n);
    for (auto &[l, r] : d) scanf("%d %d", &l, &r);
    sort(d.begin(), d.end());

    scanf("%d", &q);

    while (q--) {
        int a, b, dem = 0, xa = -1, i = 0;
        scanf("%d %d", &a, &b);

        long long toi = a - 1LL;

        while (toi < b) {
            while (i < n && d[i].first <= toi + 1) xa = max(xa, d[i++].second);
            if (xa <= toi) break;
            toi = xa;
            dem++;
        }

        printf("%d\n", toi >= b ? dem : -1);
    }

    return 0;
}
