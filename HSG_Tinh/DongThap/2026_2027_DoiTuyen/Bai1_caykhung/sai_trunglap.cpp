// SAI: quên các đỉnh có cùng giá trị.

#include <bits/stdc++.h>
using namespace std;

int c[1000001], h[1000001];
int goc(int x) { while (c[x] != x) x = c[x] = c[c[x]]; return x; }

int main() {
    int n;
    scanf("%d", &n);
    for (int x; n--; ) scanf("%d", &x), h[x] = 1;
    iota(c, c + 1000001, 0);
    long long s = 0;
    for (int g = 1000000; g; g--) { int d = 0; for (int x = g; x <= 1000000; x += g) if (h[x]) { int r = goc(x); if (!d) d = r; else if (r != d) c[r] = d, s += g; } }
    printf("%lld\n", s);
}
