// SAI: dùng int 32 bit cho tổng d.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<long long> up(n + 2), a(n + 2, 0); vector<int> pos(n + 2, 0);
        vector<int> p(n), x(n), l(n + 2), r(n + 2);
        for (int i = 1; i <= n; i++) cin >> up[i];
        for (int i = 2; i <= n; i++) {
            long long d;
            cin >> d;
            pos[i] = (int)((unsigned)pos[i - 1] + (unsigned)d);
        }
        for (int &v : p) cin >> v;
        for (int &v : x) cin >> v;
        for (int i = 2; i <= n; i++) up[i] = min(up[i], up[i - 1] + pos[i] - pos[i - 1]);
        for (int i = n - 1; i >= 1; i--) up[i] = min(up[i], up[i + 1] + pos[i + 1] - pos[i]);

        for (int i = 0; i <= n + 1; i++) l[i] = i - 1, r[i] = i + 1;
        for (int k = n - 1; k >= 0; k--) {
            int i = p[k];
            r[l[i]] = r[i];
            l[r[i]] = l[i];  // l[i], r[i] giữ nguyên: hai trạm đã đặt gần nhất vào lúc đặt i
        }
        for (int k = 0; k < n; k++) {
            int i = p[k];
            long long lo = 1, hi = up[i];
            if (l[i] >= 1) {
                long long D = pos[i] - pos[l[i]];
                lo = max(lo, a[l[i]] - D);
                hi = min(hi, a[l[i]] + D);
            }
            if (r[i] <= n) {
                long long D = pos[r[i]] - pos[i];
                lo = max(lo, a[r[i]] - D);
                hi = min(hi, a[r[i]] + D);
            }
            a[i] = x[k] ? lo : hi;
        }
        for (int i = 1; i <= n; i++) cout << a[i] << (i < n ? ' ' : '\n');
    }
}
