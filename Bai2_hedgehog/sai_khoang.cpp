// HEDGEHOG - loi giai SAI de kiem tra test: chi giu [min, max] cua (tao - le) roi coi moi gia tri cung tinh chan le
// trong khoang deu dat duoc. O(N^2). Test tot phai lam no sai.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n; scanf("%d", &n);
    vector<array<int, 3>> p(n);
    for (auto &q : p) scanf("%d %d %d", &q[0], &q[1], &q[2]);
    sort(p.begin(), p.end());
    vector<int> best(n, 1), mn(n), mx(n);
    for (int i = 0; i < n; i++) {
        int v = p[i][2] == 1 ? 1 : -1;
        for (int j = 0; j < i; j++) if (p[j][1] <= p[i][1]) best[i] = max(best[i], best[j] + 1);
        mn[i] = INT_MAX; mx[i] = INT_MIN;
        if (best[i] == 1) { mn[i] = mx[i] = v; continue; }
        for (int j = 0; j < i; j++)
            if (p[j][1] <= p[i][1] && best[j] == best[i] - 1) { mn[i] = min(mn[i], mn[j] + v); mx[i] = max(mx[i], mx[j] + v); }
    }
    int L = *max_element(best.begin(), best.end()), lo = INT_MAX, hi = INT_MIN;
    for (int i = 0; i < n; i++) if (best[i] == L) { lo = min(lo, mn[i]); hi = max(hi, mx[i]); }
    int ans = (lo <= 0 && 0 <= hi) ? (L % 2) : min(abs(lo), abs(hi));
    printf("%d %d\n", L, ans);
}
