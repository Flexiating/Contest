// THEMAYMAN - Subtask 2 (N <= 5000). Độ phức tạp O(N^2 log A).
// Ý tưởng: cố định l, cho r tăng dần. Khi thêm a_r chỉ có vài số nguyên tố đổi số mũ,
// nên giữ biến bad = số lượng số nguyên tố có số mũ KHÔNG chia hết cho K.
// Đoạn [l, r] may mắn khi và chỉ khi bad = 0. Phân tích nhanh bằng sàng ước nguyên tố nhỏ nhất.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int V = 1000000;
int spf[V + 1];   // spf[x]: ước nguyên tố nhỏ nhất của x
void sieve() {
    for (int i = 2; i <= V; i++) if (!spf[i])
        for (int j = i; j <= V; j += i) if (!spf[j]) spf[j] = i;
}

int e[V + 1];
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    if (fopen("themayman.inp", "r")) { freopen("themayman.inp", "r", stdin); freopen("themayman.out", "w", stdout); }
    sieve();
    int n; ll K; cin >> n >> K;
    vector<vector<pair<int,int>>> f(n);           // f[i]: các cặp (số nguyên tố, số mũ) của a_i
    for (auto &v : f) {
        int x; cin >> x;
        while (x > 1) { int p = spf[x], c = 0; while (x % p == 0) { x /= p; c++; } v.push_back({p, c}); }
    }
    ll ans = 0;
    for (int l = 0; l < n; l++) {
        int bad = 0;
        for (int r = l; r < n; r++) {
            for (auto [p, c] : f[r]) {
                bad -= e[p] != 0;
                e[p] = (e[p] + c) % K;
                bad += e[p] != 0;
            }
            ans += bad == 0;
        }
        for (int r = l; r < n; r++) for (auto [p, c] : f[r]) e[p] = 0;
    }
    cout << ans << "\n";
}
