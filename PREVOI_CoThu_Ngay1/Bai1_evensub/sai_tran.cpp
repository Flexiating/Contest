#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static void moFile() {
    if (FILE *f = fopen("EVENSUB.INP", "r")) { fclose(f); freopen("EVENSUB.INP", "r", stdin); freopen("EVENSUB.OUT", "w", stdout); }
}
// SAI: tràn int. Chia để trị O(n log n). max - min chẵn <=> max và min cùng tính chẵn lẻ.
// Với mỗi đầu trái i ở nửa trái, đầu phải j chia làm 3 đoạn: cả max, min đều nằm bên trái;
// đúng một trong hai nằm bên phải; cả hai nằm bên phải. Mỗi đoạn đếm bằng mảng cộng dồn theo tính chẵn lẻ.
int n, a[100005], mx[100005], mn[100005], cM[100005][2], cN[100005][2], cX[100005][2];
int solve(int l, int r) {
    if (l == r) return 1;
    int m = (l + r) / 2;
    int res = solve(l, m) + solve(m + 1, r);
    cM[m][0] = cM[m][1] = cN[m][0] = cN[m][1] = cX[m][0] = cX[m][1] = 0;
    for (int j = m + 1; j <= r; j++) {
        mx[j] = j == m + 1 ? a[j] : max(mx[j - 1], a[j]);
        mn[j] = j == m + 1 ? a[j] : min(mn[j - 1], a[j]);
        for (int b = 0; b < 2; b++) {
            cM[j][b] = cM[j - 1][b] + ((mx[j] & 1) == b);
            cN[j][b] = cN[j - 1][b] + ((mn[j] & 1) == b);
            cX[j][b] = cX[j - 1][b] + (((mx[j] ^ mn[j]) & 1) == b);
        }
    }
    int M = 0, N = INT_MAX, p = m, q = m;  // p: max còn ở bên trái, q: min còn ở bên trái
    for (int i = m; i >= l; i--) {
        M = max(M, a[i]); N = min(N, a[i]);
        while (p < r && mx[p + 1] <= M) p++;
        while (q < r && mn[q + 1] >= N) q++;
        int lo = min(p, q), hi = max(p, q);
        if (((M ^ N) & 1) == 0) res += lo - m;
        if (p > q) res += cN[hi][M & 1] - cN[lo][M & 1];
        else res += cM[hi][N & 1] - cM[lo][N & 1];
        res += cX[r][0] - cX[hi][0];
    }
    return res;
}
int main() {
    moFile();
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) scanf("%d", a + i);
    printf("%d\n", solve(1, n));
}
