// SAI: quên trường hợp X còn thừa số nguyên tố lớn hơn 1000.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q, dem = 0;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    cin >> q;
    while (q--) {
        int x, l, r;
        cin >> x >> l >> r;
        for (int p = 1001; p <= 1100; p++) while (x % p == 0 && p % 2 && p % 3 && p % 5 && p % 7 && p % 11 && p % 13 && p % 17 && p % 19 && p % 23 && p % 29 && p % 31) x /= p;
        long long t = 1 % x;
        for (int i = l; i <= r; i++) t = t * a[i] % x;
        dem += t == 0;
    }
    cout << dem << '\n';
}
