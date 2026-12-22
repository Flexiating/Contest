// THEMAYMAN - Subtask 1 (N <= 200, a_i <= 50). Độ phức tạp O(N^3).
// Ý tưởng: một số là luỹ thừa bậc K khi và chỉ khi số mũ của MỌI thừa số nguyên tố chia hết cho K.
// Không nhân các số lại (tràn số), mà cộng số mũ của từng số nguyên tố trên đoạn [l, r].
// Duyệt mọi đoạn, mỗi đoạn tính lại số mũ từ đầu.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    if (fopen("themayman.inp", "r")) { freopen("themayman.inp", "r", stdin); freopen("themayman.out", "w", stdout); }
    int n; ll K; cin >> n >> K;
    vector<int> a(n);
    for (auto &x : a) cin >> x;
    ll ans = 0;
    for (int l = 0; l < n; l++)
        for (int r = l; r < n; r++) {
            int e[51] = {0};
            for (int i = l; i <= r; i++) {
                int x = a[i];
                for (int p = 2; p <= x; p++) while (x % p == 0) { e[p]++; x /= p; }
            }
            bool ok = true;
            for (int p = 2; p <= 50; p++) if (e[p] % K) ok = false;
            ans += ok;
        }
    cout << ans << "\n";
}
