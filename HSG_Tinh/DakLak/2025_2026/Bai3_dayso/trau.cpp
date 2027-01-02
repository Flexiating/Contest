// Trâu: thử mọi cặp, O(mnk)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n, k;
    cin >> m >> n >> k;

    vector<long long> x(m), y(n);
    for (auto &v : x) cin >> v;
    for (auto &v : y) cin >> v;

    while (k--) {
        long long s, tot = LLONG_MAX;
        cin >> s;

        for (long long a : x) {
            for (long long b : y) tot = min(tot, llabs(a + b - s));
        }

        cout << tot << '\n';
    }

    return 0;
}
