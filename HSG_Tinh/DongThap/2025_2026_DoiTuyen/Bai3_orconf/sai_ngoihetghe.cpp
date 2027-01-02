// SAI: còn ghế thì bắt ngồi, kể cả người thích đứng hơn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);

    vector<array<long long, 3>> e;
    vector<long long> b(n), d(n);

    for (int i = 0; i < n; i++) {
        long long a, s, f;
        scanf("%lld %lld %lld %lld", &a, &b[i], &s, &f);
        d[i] = a - b[i];
        e.push_back({s, 1, i});
        e.push_back({f, 0, i});
    }

    sort(e.begin(), e.end());

    set<pair<long long, int>> ngoi, cho;
    long long tong = 0, kq = 0, truoc = 0;

    for (auto [t, den, i] : e) {
        kq += tong * (t - truoc);
        truoc = t;

        if (den) {
            tong += b[i] + d[i];
            ngoi.insert({d[i], i});
            if ((int)ngoi.size() > m) {
                auto x = *ngoi.begin();
                ngoi.erase(x), cho.insert(x), tong -= x.first;
            }
        } else {
            tong -= b[i];
            if (cho.erase({d[i], i})) continue;
            ngoi.erase({d[i], i}), tong -= d[i];
            if (!cho.empty()) {
                auto x = *cho.rbegin();
                cho.erase(x), ngoi.insert(x), tong += x.first;
            }
        }
    }

    printf("%lld\n", kq);

    return 0;
}
