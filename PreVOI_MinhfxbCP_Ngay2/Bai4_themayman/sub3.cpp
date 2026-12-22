// THEMAYMAN - Subtask 3 (a_i <= 10). Độ phức tạp O(N log N).
// Ý tưởng: chỉ có 4 số nguyên tố 2, 3, 5, 7. Gọi S_i là bộ 4 số mũ của a_1 a_2 ... a_i, lấy dư cho K.
// Đoạn [l, r] may mắn <=> S_r = S_{l-1}. Bài toán thành: đếm số cặp chỉ số có bộ 4 số giống nhau.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    if (fopen("themayman.inp", "r")) { freopen("themayman.inp", "r", stdin); freopen("themayman.out", "w", stdout); }
    int n; ll K; cin >> n >> K;
    const int P[4] = {2, 3, 5, 7};
    array<ll, 4> s = {0, 0, 0, 0};
    map<array<ll, 4>, int> cnt;
    cnt[s] = 1;                                   // S_0
    ll ans = 0;
    for (int i = 0; i < n; i++) {
        int x; cin >> x;
        for (int j = 0; j < 4; j++) while (x % P[j] == 0) { x /= P[j]; s[j] = (s[j] + 1) % K; }
        ans += cnt[s]++;                          // số vị trí trước đó có cùng bộ số mũ
    }
    cout << ans << "\n";
}
