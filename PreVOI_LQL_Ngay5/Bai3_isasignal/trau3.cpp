// Cách khác, O(n log n): tìm hai trạm đã đặt gần nhất bằng set. Dùng đối chiếu test lớn.
#include <bits/stdc++.h>
using namespace std;
int main() { ios::sync_with_stdio(false); cin.tie(nullptr); int T; cin >> T;
    while (T--) { int n; cin >> n; vector<long long> b(n + 1), q(n + 1, 0), a(n + 1); vector<int> p(n), x(n); set<int> S;
        for (int i = 1; i <= n; i++) cin >> b[i]; for (int i = 2; i <= n; i++) { cin >> q[i]; q[i] += q[i-1]; } for (int i = 2; i <= n; i++) b[i] = min(b[i], b[i-1] + q[i] - q[i-1]); for (int i = n - 1; i; i--) b[i] = min(b[i], b[i+1] + q[i+1] - q[i]); for (auto &v : p) cin >> v; for (auto &v : x) cin >> v;
        for (int k = 0; k < n; k++) { int i = p[k]; long long lo = 1, hi = b[i]; auto it = S.lower_bound(i);
            if (it != S.end()) lo = max(lo, a[*it] - (q[*it] - q[i])), hi = min(hi, a[*it] + q[*it] - q[i]);
            if (it != S.begin()) { --it; lo = max(lo, a[*it] - (q[i] - q[*it])), hi = min(hi, a[*it] + q[i] - q[*it]); }
            a[i] = x[k] ? lo : hi; S.insert(i); }
        for (int i = 1; i <= n; i++) cout << a[i] << (i < n ? ' ' : '\n'); } }
