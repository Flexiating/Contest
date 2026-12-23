#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static void moFile() {
    if (FILE *f = fopen("LOTTERY.INP", "r")) { fclose(f); freopen("LOTTERY.INP", "r", stdin); freopen("LOTTERY.OUT", "w", stdout); }
}
// Liệt kê mọi đường đi đơn từ từng đỉnh. Đủ cho N <= 10 và cho cây.
const int MOD = 1000000007;
int n, m, c[4005]; bool d[4005]; vector<int> g[4005];
void go(int u, int l) { d[u] = 1; if (++c[l] == MOD) c[l] = 0; for (int v : g[u]) if (!d[v]) go(v, l + 1); d[u] = 0; }
int main() {
    moFile();
    scanf("%d %d", &n, &m);
    for (int i = 0, u, v; i < m; i++) { scanf("%d %d", &u, &v); g[u].push_back(v); g[v].push_back(u); }
    for (int i = 1; i <= n; i++) go(i, 1);
    for (int i = 1; i <= n; i++) printf("%d ", c[i]);
}
