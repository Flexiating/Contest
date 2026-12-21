// SHOESORT - trau O(N^2): tham lam ro rang. Lay chiec dau hang, tim chiec cung co khac chan gan nhat
// ben phai, keo ve sat canh (moi buoc keo la mot lan doi cho), doi them 1 lan neu chiec dau la giay phai.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; scanf("%d", &n);
    vector<int> v(2 * n);
    for (auto &x : v) scanf("%d", &x);
    long long ans = 0;
    while (!v.empty()) {
        int x = v[0];
        size_t j = 1;
        while (v[j] != -x) j++;
        ans += j - 1 + (x > 0 ? 1 : 0);
        v.erase(v.begin() + j); v.erase(v.begin());
    }
    printf("%lld\n", ans);
}
