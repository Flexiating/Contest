// Dãy con - lời giải trâu O(N * V): thử mọi đoạn có độ dài từ U tới V.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, u, v;
    cin >> n >> u >> v;
    vector<long long> a(n);
    for (auto &x : a) cin >> x;

    long long kq = LLONG_MIN;

    for (int i = 0; i < n; i++) {
        long long t = 0;

        for (int j = i; j < n && j - i + 1 <= v; j++) {
            t += a[j];
            if (j - i + 1 >= u) kq = max(kq, t);
        }
    }

    cout << kq << '\n';
}
