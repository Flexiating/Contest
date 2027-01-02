// Sai: cho phép hai điểm số bằng nhau đứng liền nhau trong dãy.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> v(n), w(n);
    for (int &x : v) cin >> x;
    for (int &x : w) cin >> x;
    auto b = v;
    sort(b.begin(), b.end());
    vector<long long> c(n + 1);
    long long kq = 0;
    for (int i = 0; i < n; i++) {
        long long t = 0;
        int h = upper_bound(b.begin(), b.end(), v[i]) - b.begin();
        for (int p = h; p; p -= p & -p) t = max(t, c[p]);
        t += w[i], kq = max(kq, t);
        for (int p = h; p <= n; p += p & -p) c[p] = max(c[p], t);
    }
    cout << kq << '\n';
    return 0;
}
