// TASK - Xu li cong viec. O(n k log n).
// dp[j][i] = min_{p < i} dp[j-1][p] + max(a[p+1..i]) + max(b[p+1..i]).
// Moi lop j: cay phan doan luu dp[j-1][p] + max a + max b voi moi p; khi them i, hai ngan xep don dieu
// cho biet nhung doan p co max thay doi, cong them hieu tren doan do; lay min toan cay.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int n, k;
vector<ll> mn, lz;
void build(int v, int l, int r, const vector<ll> &d) {
    lz[v] = 0;
    if (l == r) { mn[v] = d[l]; return; }
    int m = (l + r) / 2;
    build(2 * v, l, m, d); build(2 * v + 1, m + 1, r, d);
    mn[v] = min(mn[2 * v], mn[2 * v + 1]);
}
void add(int v, int l, int r, int x, int y, ll w) {
    if (x <= l && r <= y) { mn[v] += w; lz[v] += w; return; }
    int m = (l + r) / 2;
    if (x <= m) add(2 * v, l, m, x, y, w);
    if (y > m) add(2 * v + 1, m + 1, r, x, y, w);
    mn[v] = min(mn[2 * v], mn[2 * v + 1]) + lz[v];
}
ll query(int v, int l, int r, int y) {               // min tren [0, y]
    if (r <= y) return mn[v];
    int m = (l + r) / 2;
    ll res = query(2 * v, l, m, y);
    if (y > m) res = min(res, query(2 * v + 1, m + 1, r, y));
    return res + lz[v];
}
int main() {
    if (scanf("%d %d", &n, &k) != 2) return 0;
    vector<ll> a(n + 1), b(n + 1);
    for (int i = 1; i <= n; i++) scanf("%lld", &a[i]);
    for (int i = 1; i <= n; i++) scanf("%lld", &b[i]);
    mn.assign(4 * n + 4, 0); lz.assign(4 * n + 4, 0);
    const ll BIG = 1e15;                             // lon hon moi dap an (<= 2e11), khong tran khi cong them
    vector<ll> d(n + 1, BIG), e(n + 1);
    d[0] = 0;
    for (int j = 1; j <= k; j++) {
        build(1, 0, n - 1, d);
        vector<int> sa, sb;                          // chi so cua cac max, giam nghiem ngat
        e[0] = BIG;
        auto push = [&](vector<int> &st, const vector<ll> &c, int i) {
            add(1, 0, n - 1, i - 1, i - 1, c[i]);
            while (!st.empty() && c[st.back()] <= c[i]) {
                int t = st.back(); st.pop_back();
                int lo = st.empty() ? 0 : st.back();   // p trong [lo, t-1] dang co max = c[t]
                add(1, 0, n - 1, lo, t - 1, c[i] - c[t]);
            }
            st.push_back(i);
        };
        for (int i = 1; i <= n; i++) {
            push(sa, a, i); push(sb, b, i);
            e[i] = min(BIG, query(1, 0, n - 1, i - 1));
        }
        d = e;
    }
    printf("%lld\n", d[n]);
}
