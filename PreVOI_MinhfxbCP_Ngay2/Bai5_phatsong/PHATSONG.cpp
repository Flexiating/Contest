// PHATSONG - Phát sóng trực tiếp. Lời giải đầy đủ, O(N log^2 N).
// Phân rã trọng tâm: với trọng tâm c, mỗi đỉnh v có L_v = max l, R_v = min r trên đường đi c -> v.
// Bỏ các đỉnh có R_v - L_v < K. Cặp (u, v) đi qua c đạt yêu cầu <=> min(R_u, R_v) - max(L_u, L_v) >= K,
// tức là đồng thời R_u - L_v >= K và R_v - L_u >= K.
// Đếm phần bù: gọi A là "R_u - L_v < K", B là "R_v - L_u < K". A và B KHÔNG thể cùng xảy ra, vì cộng lại được
// (R_u - L_u) + (R_v - L_v) < 2K, trái với việc cả hai đỉnh đều có R - L >= K.
// Do đó số cặp hỏng = số cặp CÓ THỨ TỰ (i, j) với R_i < L_j + K: chỉ cần sắp xếp R và L rồi chạy hai con trỏ.
// Cuối cùng trừ các cặp nằm trong cùng một cây con của c. Không dùng đệ quy.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 100005;
int n; ll K;
vector<array<int, 3>> g[N];
bool del[N]; int sz[N], par_[N];
struct Item { int v, p; ll L, R; };
vector<Item> q;
ll countPairs(vector<ll> &L, vector<ll> &R) {     // số cặp hợp lệ trong một tập đỉnh đã lọc
    sort(L.begin(), L.end()); sort(R.begin(), R.end());
    ll m = L.size(), bad = 0; size_t i = 0;
    for (ll x : L) { while (i < R.size() && R[i] < x + K) i++; bad += i; }
    return m * (m - 1) / 2 - bad;
}
int centroid(int s) {
    static vector<int> o; o.clear(); o.push_back(s); par_[s] = 0;
    for (size_t i = 0; i < o.size(); i++) { int u = o[i]; sz[u] = 1; for (auto &e : g[u]) if (!del[e[0]] && e[0] != par_[u]) { par_[e[0]] = u; o.push_back(e[0]); } }
    int tot = o.size(), best = s;
    for (int i = tot - 1; i >= 0; i--) {          // đỉnh sâu nhất gặp đầu tiên có sz >= tot/2 là trọng tâm
        int u = o[i];
        if (sz[u] * 2 >= tot) { best = u; break; }
        sz[par_[u]] += sz[u];
    }
    return best;
}
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    if (fopen("phatsong.inp", "r")) { freopen("phatsong.inp", "r", stdin); freopen("phatsong.out", "w", stdout); }
    cin >> n >> K;
    for (int i = 1; i < n; i++) { int u, v, l, r; cin >> u >> v >> l >> r; g[u].push_back({v, l, r}); g[v].push_back({u, l, r}); }
    ll ans = 0;
    vector<int> st = {1};
    vector<ll> aL, aR, bL, bR;
    while (!st.empty()) {
        int c = centroid(st.back()); st.pop_back();
        aL.assign(1, 0); aR.assign(1, (ll)4e9);   // chính trọng tâm: chưa có ràng buộc nào
        for (auto &e : g[c]) if (!del[e[0]]) {
            bL.clear(); bR.clear(); q.clear();
            if (e[2] - e[1] >= K) q.push_back({e[0], c, e[1], e[2]});
            for (size_t i = 0; i < q.size(); i++) {
                Item x = q[i]; bL.push_back(x.L); bR.push_back(x.R);
                for (auto &f : g[x.v]) if (!del[f[0]] && f[0] != x.p) {
                    ll L = max<ll>(x.L, f[1]), R = min<ll>(x.R, f[2]);
                    if (R - L >= K) q.push_back({f[0], x.v, L, R});
                }
            }
            aL.insert(aL.end(), bL.begin(), bL.end()); aR.insert(aR.end(), bR.begin(), bR.end());
            ans -= countPairs(bL, bR);
        }
        ans += countPairs(aL, aR);
        del[c] = true;
        for (auto &e : g[c]) if (!del[e[0]]) st.push_back(e[0]);
    }
    cout << ans << "\n";
}
