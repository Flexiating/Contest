// Sai: luôn đòi độ cao tăng nghiêm ngặt, sai khi D = 0.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, d;
    cin >> n >> d;
    d = max(d, 1LL);
    map<long long, int> f;
    int kq = 0;
    while (n--) {
        long long x;
        cin >> x;
        auto it = f.upper_bound(x - d);
        int t = it == f.begin() ? 1 : prev(it)->second + 1;
        kq = max(kq, t);
        it = f.upper_bound(x);
        if (it != f.begin() && prev(it)->second >= t) continue;
        while (it != f.end() && it->second <= t) it = f.erase(it);
        f[x] = t;
    }
    cout << kq << '\n';
    return 0;
}
