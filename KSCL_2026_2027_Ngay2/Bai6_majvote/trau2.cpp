// MAJVOTE - trau2 (N <= 150): voi tung ban i, quy hoach dong tu la len goc theo duong di cua xau i.
// Trang thai s = so ban cua S trong nhanh dang chua i. Tai moi nut re nhanh tren duong, anh em co k ban:
// chon a ban trong do (C(k, a) cach), nhanh cua i thang khi s >= a (bit cua i la 1) hoac s > a (bit 0).
// Khac cach lam cua loi giai chinh (tu goc xuong), dung de doi chieu. Dung so lon? Khong: modulo, to hop Pascal.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n, m; ll mod; scanf("%d %d %lld", &n, &m, &mod);
    vector<string> s(n); char b[1105];
    for (auto &x : s) { scanf("%1100s", b); x = b; }
    vector<vector<ll>> C(n + 1, vector<ll>(n + 1, 0));
    for (int i = 0; i <= n; i++) { C[i][0] = 1 % mod; for (int k = 1; k <= i; k++) C[i][k] = (C[i - 1][k - 1] + C[i - 1][k]) % mod; }
    for (int i = 0; i < n; i++) {
        int g = 0; for (int x = 0; x < n; x++) g += s[x] == s[i];
        vector<ll> dp(n + 1, 0);
        for (int c = 1; c <= g; c++) dp[c] = C[g - 1][c - 1];
        for (int j = m - 1; j >= 0; j--) {
            int k = 0;                               // anh em tai do sau j: chung j ky tu dau, khac ky tu j
            for (int x = 0; x < n; x++) if (s[x].compare(0, j, s[i], 0, j) == 0 && s[x][j] != s[i][j]) k++;
            if (!k) continue;
            vector<ll> nd(n + 1, 0);
            for (int st = 1; st <= n; st++) if (dp[st]) for (int a = 0; a <= k && st + a <= n; a++) {
                if (s[i][j] == '1' ? st >= a : st > a) nd[st + a] = (nd[st + a] + dp[st] * C[k][a]) % mod;
            }
            dp = nd;
        }
        ll r = 0; for (int st = 1; st <= n; st++) r = (r + dp[st]) % mod;
        printf("%lld%c", r, i + 1 < n ? ' ' : '\n');
    }
}
