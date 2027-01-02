// Sai: khi có nhiều số cùng số ước thì lấy số lớn nhất.

#include <bits/stdc++.h>
using namespace std;

const int P[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53};
vector<pair<long long, int>> v;

void sinh(int i, int e, long long x, int d) {
    v.push_back({x, d});
    if (i == 16) return;

    for (int k = 1; k <= e && x <= 1000000000000000000LL / P[i]; k++) {
        x *= P[i];
        sinh(i + 1, k, x, d * (k + 1));
    }
}

int main() {
    sinh(0, 60, 1, 1);
    sort(v.begin(), v.end());
    vector<pair<long long, int>> k;
    for (auto x : v) if (k.empty() || x.second >= k.back().second) k.push_back(x);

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
