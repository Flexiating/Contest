// THEMAYMAN - Subtask 4 (K = 2). Độ phức tạp O(A log log A + N log N).
// Ý tưởng: tích là số chính phương <=> mỗi số nguyên tố xuất hiện chẵn lần.
// Gán cho mỗi số nguyên tố một số ngẫu nhiên 64 bit, XOR các số ngẫu nhiên lại: số xuất hiện chẵn lần tự triệt tiêu.
// Hai tiền tố có cùng giá trị XOR <=> (với xác suất gần như 1) cùng tính chẵn lẻ của mọi số mũ.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int V = 1000000;
int spf[V + 1];   // spf[x]: ước nguyên tố nhỏ nhất của x
void sieve() {
    for (int i = 2; i <= V; i++) if (!spf[i])
        for (int j = i; j <= V; j += i) if (!spf[j]) spf[j] = i;
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    if (fopen("themayman.inp", "r")) { freopen("themayman.inp", "r", stdin); freopen("themayman.out", "w", stdout); }
    sieve();
    mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    vector<unsigned long long> rd(V + 1);
    for (auto &x : rd) x = rng();
    int n; ll K; cin >> n >> K;
    vector<unsigned long long> h(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        int x; cin >> x;
        h[i] = h[i - 1];
        while (x > 1) { h[i] ^= rd[spf[x]]; x /= spf[x]; }
    }
    sort(h.begin(), h.end());
    ll ans = 0;
    for (int i = 0, j; i <= n; i = j) {           // nhóm c giá trị bằng nhau cho c(c-1)/2 đoạn
        for (j = i; j <= n && h[j] == h[i]; j++);
        ans += (ll)(j - i) * (j - i - 1) / 2;
    }
    cout << ans << "\n";
}
