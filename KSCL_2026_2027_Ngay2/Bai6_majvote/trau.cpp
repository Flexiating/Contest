// MAJVOTE - trau vet can moi tap S (N <= 20): mo phong dung thuat toan trong de.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m; long long mod; scanf("%d %d %lld", &n, &m, &mod);
    vector<string> s(n); char b[64];
    for (auto &x : s) { scanf("%63s", b); x = b; }
    vector<unsigned> col(m, 0);                     // col[j]: tap ban thich diem j
    for (int j = 0; j < m; j++) for (int i = 0; i < n; i++) if (s[i][j] == '1') col[j] |= 1u << i;
    vector<long long> cnt(n, 0);
    for (unsigned S = 1; S < (1u << n); S++) {
        unsigned alive = S;
        for (int j = 0; j < m; j++) {
            unsigned like = alive & col[j], dis = alive & ~col[j];
            if (__builtin_popcount(like) >= __builtin_popcount(dis)) alive = like; else alive = dis;
        }
        for (int i = 0; i < n; i++) if (alive >> i & 1) cnt[i]++;
    }
    for (int i = 0; i < n; i++) printf("%lld%c", cnt[i] % mod, i + 1 < n ? ' ' : '\n');
}
