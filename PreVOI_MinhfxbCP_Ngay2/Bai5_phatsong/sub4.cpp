// PHATSONG - Subtask 4 (r_i <= 20). Độ phức tạp O(20 N alpha(N)).
// Ý tưởng: xét buổi phát bắt đầu ở thời điểm nguyên t (kết thúc ở t + K). Giữ các đường truyền có l <= t và r >= t + K;
// các cặp trạm phát được chính là các cặp cùng thành phần liên thông: đếm bằng DSU.
// Một cặp có thể phát được ở nhiều t, nhưng các t đó luôn là một đoạn liên tiếp [L, R - K]. Trên một đoạn liên tiếp:
//    (số điểm t) - (số cặp điểm kề nhau t, t+1) = 1.
// Vậy đáp án = tổng theo t (số cặp phát được ở t) - tổng theo t (số cặp phát được ở cả t và t+1).
// Phát được ở cả t và t+1 <=> mọi đường truyền trên đường đi có l <= t và r >= t + 1 + K.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int n; ll K;
vector<array<int, 4>> E;
vector<int> p, sz;
int root(int x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; }
ll pairsOf(ll a, ll b) {                          // số cặp nối được bằng các cạnh hoạt động suốt [a, b]
    for (int i = 1; i <= n; i++) p[i] = i, sz[i] = 1;
    ll s = 0;
    for (auto &e : E) if (e[2] <= a && e[3] >= b) {
        int x = root(e[0]), y = root(e[1]);
        if (sz[x] < sz[y]) swap(x, y);
        s += (ll)sz[x] * sz[y]; sz[x] += sz[y]; p[y] = x;
    }
    return s;
}
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    if (fopen("phatsong.inp", "r")) { freopen("phatsong.inp", "r", stdin); freopen("phatsong.out", "w", stdout); }
    cin >> n >> K;
    E.resize(n - 1); p.resize(n + 1); sz.resize(n + 1);
    for (auto &e : E) cin >> e[0] >> e[1] >> e[2] >> e[3];
    ll ans = 0;
    for (ll t = 0; t + K <= 20; t++) ans += pairsOf(t, t + K) - pairsOf(t, t + K + 1);
    cout << ans << "\n";
}
