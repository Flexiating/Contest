#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static void moFile() {
    if (FILE *f = fopen("EVENSUB.INP", "r")) { fclose(f); freopen("EVENSUB.INP", "r", stdin); freopen("EVENSUB.OUT", "w", stdout); }
}
// O(n^2), chỉ đủ cho n <= 1000.
int n, a[100005];
int main() {
    moFile();
    scanf("%d", &n);
    for (int i = 0; i < n; i++) scanf("%d", a + i);
    ll r = 0;
    for (int i = 0; i < n; i++) {
        int M = a[i], N = a[i];
        for (int j = i; j < n; j++) { M = max(M, a[j]); N = min(N, a[j]); r += !((M ^ N) & 1); }
    }
    printf("%lld\n", r);
}
