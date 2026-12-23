#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static void moFile() {
    if (FILE *f = fopen("SIMULATION.INP", "r")) { fclose(f); freopen("SIMULATION.INP", "r", stdin); freopen("SIMULATION.OUT", "w", stdout); }
}
// SAI: con trỏ quay vòng khi vượt biên.
int n, m, vx[100005], vy[100005];
int main() {
    moFile();
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) scanf("%d %d", vx + i, vy + i);
    scanf("%d", &m);
    int p = 1; char c;
    while (m--) {
        scanf(" %c", &c);
        if (c == 'F') { p = p % n + 1; }
        else if (c == 'B') { p = (p + n - 2) % n + 1; }
        else if (c == 'C') scanf("%d %d", vx + p, vy + p);
        else {
            int x = 1, y = 1, r = 0;
            for (int i = 1; i <= n; i++) { int X = x + vx[i], Y = y + vy[i]; r += ((X > 0) != (x > 0)) + ((Y > 0) != (y > 0)); x = X; y = Y; }
            printf("%d\n", r);
        }
    }
}
