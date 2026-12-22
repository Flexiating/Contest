// PHATSONG - Subtask 1 (N <= 300). Độ phức tạp O(N^3).
// Ý tưởng: với mỗi cặp (u, v) đi ngược từ u và từ v lên tổ tiên chung, lấy L = max l, R = min r trên đường đi.
// Mọi đường truyền cùng hoạt động trong đoạn [L, R], nên cặp (u, v) đạt yêu cầu <=> R - L >= K.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int n; ll K;
vector<array<ll, 3>> g[305];
int par[305], dep[305]; ll pl[305], pr[305];
void dfs(int u, int p) {
    for (auto [v, l, r] : g[u]) if (v != p) { par[v] = u; dep[v] = dep[u] + 1; pl[v] = l; pr[v] = r; dfs(v, u); }
}
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    if (fopen("phatsong.inp", "r")) { freopen("phatsong.inp", "r", stdin); freopen("phatsong.out", "w", stdout); }
    cin >> n >> K;
    for (int i = 1; i < n; i++) { ll u, v, l, r; cin >> u >> v >> l >> r; g[u].push_back({v, l, r}); g[v].push_back({u, l, r}); }
    dfs(1, 0);
    ll ans = 0;
    for (int u = 1; u <= n; u++) for (int v = u + 1; v <= n; v++) {
        int x = u, y = v; ll L = 0, R = 2e9;
        while (x != y) {
            if (dep[x] < dep[y]) swap(x, y);
            L = max(L, pl[x]); R = min(R, pr[x]); x = par[x];
        }
        ans += R - L >= K;
    }
    cout << ans << "\n";
}
