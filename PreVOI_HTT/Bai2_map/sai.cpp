// MAP - loi giai SAI de kiem tra test (tham so mode): 1 = chi so cung vi tri (khong xe dich),
// 2 = chi xe dich theo huong khong am, 3 = chi tim hinh vuong, 4 = chi xe dich trong khoang 5 o.
#include <bits/stdc++.h>
using namespace std;
int main(int argc, char **argv) {
    int mode = atoi(argv[1]), T; cin >> T;
    while (T--) {
        int m, n; cin >> m >> n; vector<string> a(m), b(m); for (auto &x : a) cin >> x; for (auto &x : b) cin >> x;
        int best = 0;
        for (int di = -(m - 1); di < m; di++) for (int dj = -(n - 1); dj < n; dj++) {
            if (mode == 1 && (di || dj)) continue;
            if (mode == 2 && (di < 0 || dj < 0)) continue;
            if (mode == 4 && (abs(di) > 5 || abs(dj) > 5)) continue;
            vector<int> h(n + 1, 0);
            for (int i = max(0, -di); i < m && i + di < m; i++) {
                vector<pair<int, int>> st;
                for (int j = 0; j <= n; j++) {
                    bool eq = j < n && j + dj >= 0 && j + dj < n && a[i][j] == b[i + di][j + dj];
                    h[j] = eq ? h[j] + 1 : 0; int s = j;
                    while (!st.empty() && st.back().second >= h[j]) { int H = st.back().second, W = j - st.back().first; if (mode == 3) H = W = min(H, W); best = max(best, H * W); s = st.back().first; st.pop_back(); }
                    st.push_back({s, h[j]});
                }
            }
        }
        cout << best << "\n";
    }
}
