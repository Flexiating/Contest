// HEDGEHOG - loi giai trau O(N^2 * N / 64): quy hoach dong tren moi cap qua, khong dung cua so truot.
// best[i] = so qua nhieu nhat cua mot day ket thuc tai i; S[i] = tap (tao - le) cua cac day dai best[i] ket thuc tai i.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n; scanf("%d", &n);
    vector<array<int, 3>> p(n);
    for (auto &q : p) scanf("%d %d %d", &q[0], &q[1], &q[2]);
    sort(p.begin(), p.end());
    const int OFF = n;
    vector<int> best(n, 1);
    vector<vector<bool>> S(n, vector<bool>(2 * n + 1, false));
    for (int i = 0; i < n; i++) {
        int v = p[i][2] == 1 ? 1 : -1;
        for (int j = 0; j < i; j++)
            if (p[j][0] <= p[i][0] && p[j][1] <= p[i][1]) best[i] = max(best[i], best[j] + 1);
        if (best[i] == 1) { S[i][OFF + v] = true; continue; }
        for (int j = 0; j < i; j++)
            if (p[j][0] <= p[i][0] && p[j][1] <= p[i][1] && best[j] == best[i] - 1)
                for (int d = 0; d <= 2 * n; d++)
                    if (S[j][d]) S[i][d + v] = true;
    }
    int L = *max_element(best.begin(), best.end()), ans = INT_MAX;
    for (int i = 0; i < n; i++) if (best[i] == L)
        for (int d = 0; d <= 2 * n; d++) if (S[i][d]) ans = min(ans, abs(d - OFF));
    printf("%d %d\n", L, ans);
}
