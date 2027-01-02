// Xâu ngoặc đúng - lời giải trâu O(2^N * N).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;

    while (t--) {
        int n;
        string s;
        cin >> n >> s;
        vector<pair<int, int>> p(n);
        for (auto &[a, b] : p) cin >> a >> b, a--, b--;

        bool duoc = false;

        for (long long m = 0; m < 1LL << min(n, 60) && !duoc; m++) {
            vector<int> v(2 * n, 0);
            for (int i = 0; i < n; i++) { int x = m >> i & 1 ? p[i].first : p[i].second; v[x] = s[x] == '(' ? 1 : -1; }
            int d = 0;
            bool ok = true;
            for (int x : v) d += x, ok &= d >= 0;
            duoc = ok && d == 0;
        }

        cout << (duoc ? "Yes\n" : "No\n");
    }
}
