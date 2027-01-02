// SAI: duyệt theo thứ tự trong đoạn, không sắp xếp.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    vector<long long> x(n);
    for (auto &v : x) scanf("%lld", &v);
    while (q--) { int l, r; scanf("%d %d", &l, &r); long long s = 0; for (int i = l - 1; i < r; i++) if (x[i] <= s + 1) s += x[i]; printf("%lld\n", s + 1); }
}
