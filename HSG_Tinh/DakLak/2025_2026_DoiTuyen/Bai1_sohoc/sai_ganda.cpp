// Sai: chỉ dùng các tích của những số nguyên tố đầu tiên nhân với luỹ thừa của 2.

#include <bits/stdc++.h>
using namespace std;

int main() {
    const int P[] = {3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47};
    vector<pair<long long, int>> v;
    long long tich = 1;
    int d = 1;

    for (int i = 0; i <= 14; i++) {
        long long x = tich;

        for (int e = 0;; e++) {
            v.push_back({x, d * (e + 1)});
            if (x > 1000000000000000000LL / 2) break;
            x *= 2;
        }

        if (i == 14 || tich > 1000000000000000000LL / P[i]) break;
        tich *= P[i];
        d *= 2;
    }

    sort(v.begin(), v.end());
    vector<pair<long long, int>> k;
    for (auto x : v) if (k.empty() || x.second > k.back().second) k.push_back(x);

    int n;
    scanf("%d", &n);

    while (n--) {
        long long a;
        scanf("%lld", &a);
        auto it = --upper_bound(k.begin(), k.end(), make_pair(a, INT_MAX));
        printf("%lld %d\n", it->first, it->second);
    }

    return 0;
}
