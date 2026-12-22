// MAP - trau O(M^2 N^2), chinh xac (khong bam): thu moi do lech (di, dj) giua hai bang, danh dau cac o
// trung nhau, tim hinh chu nhat toan 1 lon nhat bang ngan xep don dieu.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int T; scanf("%d", &T);
    while (T--) {
        int m, n; cin >> m >> n; vector<string> a(m), b(m);
        for (auto &x : a) cin >> x;
        for (auto &x : b) cin >> x;
        int best = 0;
        for (int di = -(m - 1); di < m; di++) for (int dj = -(n - 1); dj < n; dj++) {
            vector<int> h(n + 1, 0);
            for (int i = max(0, -di); i < m && i + di < m; i++) {
                vector<pair<int, int>> st;
                for (int j = 0; j <= n; j++) {
                    bool eq = j < n && j + dj >= 0 && j + dj < n && a[i][j] == b[i + di][j + dj];
                    h[j] = eq ? h[j] + 1 : 0;
                    int s = j;
                    while (!st.empty() && st.back().second >= h[j]) { best = max(best, st.back().second * (j - st.back().first)); s = st.back().first; st.pop_back(); }
                    st.push_back({s, h[j]});
                }
            }
        }
        printf("%d\n", best);
    }
}
