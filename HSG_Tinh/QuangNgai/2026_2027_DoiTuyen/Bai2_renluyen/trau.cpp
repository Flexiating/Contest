// Trâu: thử mọi học sinh đứng trước, O(n^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> v(n), w(n), f(n);
    for (auto &x : v) cin >> x;
    for (auto &x : w) cin >> x;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) if (v[j] < v[i]) f[i] = max(f[i], f[j]);
        f[i] += w[i];
    }
    cout << *max_element(f.begin(), f.end()) << '\n';
    return 0;
}
