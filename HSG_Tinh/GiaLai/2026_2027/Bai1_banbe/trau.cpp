// Trâu: thử mọi cặp, O(n^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, k, s;
    cin >> n >> k >> s;

    vector<long long> a(n);
    for (auto &x : a) cin >> x;

    long long dem = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) dem += j - i <= k || llabs(a[i] - a[j]) <= s;
    }

    cout << dem << '\n';
    return 0;
}
