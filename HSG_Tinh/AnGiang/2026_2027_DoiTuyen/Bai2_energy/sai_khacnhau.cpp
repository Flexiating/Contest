// SAI: chỉ đếm các ước nguyên tố khác nhau.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n + 1);
    vector<set<int>> s(n + 1);
    for (int i = 1; i <= n; i++) { cin >> a[i]; int x = a[i]; for (int p = 2; p * p <= x; p++) while (x % p == 0) x /= p, s[i].insert(p); if (x > 1) s[i].insert(x); }
    for (int i = 1; i <= n; i++) {
        pair<int, int> k = {1e9, 0};
        for (int j = 1; j <= n; j++) if (j != i) { int c = s[i].size() + s[j].size(); for (int p : s[i]) c -= 2 * s[j].count(p); k = min(k, {c, j}); }
        cout << k.first << ' ' << k.second << '\n';
    }
}
