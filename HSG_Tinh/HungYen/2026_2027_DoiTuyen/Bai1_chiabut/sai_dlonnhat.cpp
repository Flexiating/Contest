// Sai: khi có nhiều d tốt như nhau thì lấy d lớn nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, l, r;
    cin >> n >> l >> r;
    vector<int> c(1000002);
    long long s = 0;
    for (int i = 0, x; i < n; i++) cin >> x, c[x]++, s += x;
    for (int i = 1000000; i; i--) c[i] += c[i + 1];

    long long tot = LLONG_MAX, chon = 0;
    for (long long d = l; d <= r; d++) {
        long long t = s;
        for (int k = d; k <= 1000000; k += d) t -= d * c[k];
        if (t <= tot) tot = t, chon = d;
    }

    cout << tot << ' ' << chon << '\n';
    return 0;
}
