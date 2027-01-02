// Trâu: thử mọi phần tử đứng trước, O(n^2 log a).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> a(n), f(n);
    for (auto &x : a) cin >> x;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) if (f[j] > f[i] && __gcd(a[i], a[j]) > 1) f[i] = f[j];
        f[i] += a[i];
    }
    cout << *max_element(f.begin(), f.end()) << '\n';
    return 0;
}
