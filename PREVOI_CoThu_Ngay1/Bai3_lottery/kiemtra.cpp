#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static void moFile() {
    if (FILE *f = fopen("LOTTERY.INP", "r")) { fclose(f); freopen("LOTTERY.INP", "r", stdin); freopen("LOTTERY.OUT", "w", stdout); }
}
// Kiểm tra độc lập một file đáp án: kiemtra <inp> <out>. Với x ngẫu nhiên, tổng s_L x^(L-1) phải bằng
// tổng theo mọi cặp (s, v) của tích (x^i + x^(k-i)) qua các chu trình và x qua các cầu trên đường từ s tới v. O(N^2).
const ll MOD = 1000000007;
int n, m, tin[4005], low_[4005], T; vector<int> g[4005], st; vector<vector<int>> B; vector<pair<int,int>> at[4005]; ll pw[4005], X;
void dfs(int u, int p) {   // tách thành phần song liên thông theo đỉnh; với xương rồng, mỗi thành phần là cầu hoặc chu trình
    tin[u] = low_[u] = ++T; st.push_back(u);
    for (int v : g[u]) if (v != p) {
        if (tin[v]) { low_[u] = min(low_[u], tin[v]); continue; }
        dfs(v, u); low_[u] = min(low_[u], low_[v]);
        if (low_[v] >= tin[u]) { vector<int> b(1, u); int x; do { x = st.back(); st.pop_back(); b.push_back(x); } while (x != v); B.push_back(b); }
    }
}
int main(int, char **a) {
    ifstream I(a[1]), O(a[2]); I >> n >> m;
    for (int i = 0, u, v; i < m; i++) { I >> u >> v; if (u == v) return puts("LOI: khuyen"), 1; g[u].push_back(v); g[v].push_back(u); }
    for (int i = 1; i <= n; i++) if (!tin[i]) { dfs(i, 0); st.clear(); }
    size_t e = 0;
    for (size_t b = 0; b < B.size(); b++) {   // các đỉnh trong b theo thứ tự quanh chu trình
        int k = B[b].size(); e += k == 2 ? 1 : k;
        for (int i = 0; i < k; i++) { at[B[b][i]].push_back({(int)b, i}); int u = B[b][i], v = B[b][(i + 1) % k]; if (!count(g[u].begin(), g[u].end(), v)) return puts("LOI: khong phai chu trinh"), 1; }
    }
    if ((int)e != m) return puts("LOI: khong phai xuong rong"), 1;
    X = 987654321; pw[0] = 1; for (int i = 1; i <= n; i++) pw[i] = pw[i - 1] * X % MOD;
    ll want = 0, got = 0, s;
    struct It { int v, b; ll w; };
    for (int r = 1; r <= n; r++) {
        vector<It> q(1, {r, -1, 1});
        while (q.size()) {
            It t = q.back(); q.pop_back(); want += t.w;
            for (auto &z : at[t.v]) if (z.first != t.b) {
                auto &c = B[z.first]; int k = c.size();
                for (int i = 0; i < k; i++) if (i != z.second) { int d = abs(i - z.second); q.push_back({c[i], z.first, t.w * (k == 2 ? X : pw[d] + pw[k - d]) % MOD}); }
            }
        }
    }
    want %= MOD;
    for (int i = 0; i < n; i++) { if (!(O >> s) || s < 0 || s >= MOD) return puts("LOI: output"), 1; got = (got + s * pw[i]) % MOD; }
    if (O >> s) return puts("LOI: thua so"), 1;
    puts(want == got ? "OK" : "SAI"); return want != got;
}
