// Sai: quên trừ các cặp thỏa cả hai điều kiện.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, k, s;
    cin >> n >> k >> s;

    vector<long long> a(n);
    for (auto &x : a) cin >> x;
    sort(a.begin(), a.end());

    long long dem = 0;
    for (int i = 0, j = 0; j < n; j++) {
        while (i < j && a[j] - a[i] > s) i++;
        dem += j - i + min<long long>(k, j);
    }

    cout << dem << '\n';
    return 0;
}
