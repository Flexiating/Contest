// Fibonacci - lời giải trâu O(N^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<long long> a(n + 1), c(n + 1, 0);
    for (int i = 1; i <= n; i++) cin >> a[i];

    set<long long> f = {0, 1};
    for (long long x = 1, y = 2; x < 2e14; swap(x, y), y += x) f.insert(x);

    c[0] = 1;

    for (int i = 1; i <= n; i++) {
        long long t = 0;

        for (int j = i; j >= 1; j--) {
            t += a[j];
            if (f.count(t)) c[i] = (c[i] + c[j - 1]) % 1000000007;
        }
    }

    cout << c[n] << '\n';
}
