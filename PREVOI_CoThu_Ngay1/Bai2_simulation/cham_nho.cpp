#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static void moFile() {
    if (FILE *f = fopen("SIMULATION.INP", "r")) { fclose(f); freopen("SIMULATION.INP", "r", stdin); freopen("SIMULATION.OUT", "w", stdout); }
}
// CHẬM: như trâu nhưng chỉ tính lại khi có thay đổi.
int n, m, vx[100005], vy[100005];
int main() {
    moFile();
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) scanf("%d %d", vx + i, vy + i);
    scanf("%d", &m);
    int p = 1; char c; int old = -1;
    while (m--) {
        scanf(" %c", &c);
        if (c == 'F') { if (p < n) p++; }
        else if (c == 'B') { if (p > 1) p--; }
        else if (c == 'C') { scanf("%d %d", vx + p, vy + p); old = -1; }
        else if (old >= 0) printf("%d\n", old);
        else {
            int x = 1, y = 1, r = 0;
            for (int i = 1; i <= n; i++) { int X = x + vx[i], Y = y + vy[i]; r += ((X > 0) != (x > 0)) + ((Y > 0) != (y > 0)); x = X; y = Y; }
            printf("%d\n", old = r);
        }
    }
}
