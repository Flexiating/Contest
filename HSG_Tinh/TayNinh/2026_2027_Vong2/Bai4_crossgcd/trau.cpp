// Kết nối khác nhóm - lời giải trâu O(N^2 log A).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n), g(n);
    for (int i = 0; i < n; i++) cin >> a[i] >> g[i];

    long long dem = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < i; j++) dem += g[i] != g[j] && __gcd(a[i], a[j]) == 1;

    cout << dem << '\n';
}
