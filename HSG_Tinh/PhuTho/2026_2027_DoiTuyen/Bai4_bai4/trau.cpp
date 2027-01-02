// Trâu: thử mọi cách tô, O(k^n).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        long long n, k, m;
        cin >> n >> k >> m;
        if (n > 8) return 0;
        vector<int> c(n), s(n);
        while (m--) {
            int p;
            cin >> p;
            cin >> c[p - 1];
        }
        function<int(int)> thu = [&](int i) -> int {
            if (i == n) return s[0] != s[n - 1];
            int dem = 0;
            for (s[i] = 1; s[i] <= k; s[i]++) if ((!c[i] || c[i] == s[i]) && (!i || s[i] != s[i - 1])) dem += thu(i + 1);
            return dem;
        };
        cout << thu(0) << '\n';
    }
    return 0;
}
