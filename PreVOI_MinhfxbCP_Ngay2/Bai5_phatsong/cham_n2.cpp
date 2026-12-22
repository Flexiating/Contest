// CỐ Ý SAI, dùng để thử độ mạnh của test: duyệt từ mọi đỉnh, có cắt nhánh, O(N^2).
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    if (fopen("phatsong.inp", "r")) { freopen("phatsong.inp", "r", stdin); freopen("phatsong.out", "w", stdout); }
    int n; ll K; cin >> n >> K;
    vector<vector<array<int, 3>>> g(n + 1);
    for (int i = 1; i < n; i++) { int u, v, l, r; cin >> u >> v >> l >> r; g[u].push_back({v, l, r}); g[v].push_back({u, l, r}); }
    ll ans = 0;
    vector<array<int, 4>> st;
    for (int s = 1; s <= n; s++) {
        st.push_back({s, 0, 0, 2000000000});
        while (!st.empty()) {
            auto [u, p, L, R] = st.back(); st.pop_back();
            if (u != s) ans++;
            for (auto [v, l, r] : g[u]) if (v != p) {
                int nl = max(L, l), nr = min(R, r);
                if (nr - nl >= K) st.push_back({v, u, nl, nr});   // đi xa hơn thì đoạn giao chỉ hẹp lại
            }
        }
    }
    cout << ans / 2 << "\n";
}
