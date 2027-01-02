// K dãy con nhỏ nhất - lời giải trâu O(2^N * N).

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, k, b, m;
    cin >> n >> k >> b >> m;
    vector<int> a(n);
    for (int &x : a) cin >> x;
    if (n > 20) for (;;) ;

    vector<vector<int>> s;
    for (int t = 1; t < 1 << n; t++) {
        vector<int> v;
        for (int i = 0; i < n; i++) if (t >> i & 1) v.push_back(a[i]);
        s.push_back(v);
    }
    sort(s.begin(), s.end());

    for (int i = 0; i < k; i++) {
        long long h = 0;
        for (int x : s[i]) h = (h * b + x) % m;
        cout << h << '\n';
    }
}
