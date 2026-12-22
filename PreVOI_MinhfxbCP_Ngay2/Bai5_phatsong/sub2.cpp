// PHATSONG - Subtask 2 (N <= 5000). Độ phức tạp O(N^2).
// Ý tưởng: từ mỗi đỉnh u duyệt cây một lần, mang theo L = max l và R = min r của đường đi từ u.
// Mỗi cặp được đếm hai lần nên chia đôi. Dùng ngăn xếp thay đệ quy để không tràn stack.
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
