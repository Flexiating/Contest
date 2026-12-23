#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static void moFile() {
    if (FILE *f = fopen("EVENSUB.INP", "r")) { fclose(f); freopen("EVENSUB.INP", "r", stdin); freopen("EVENSUB.OUT", "w", stdout); }
}
// Subtask 2 (a_i <= 3): đếm phần bù. max - min lẻ <=> dãy con chứa số 2 và chứa đúng một trong hai số 1, 3.
int main() {
    moFile();
    int n; scanf("%d", &n);
    ll res = n * (ll)(n + 1) / 2; int last[4] = {0, 0, 0, 0};
    for (int j = 1, x; j <= n; j++) {
        scanf("%d", &x); last[x] = j;
        int A = last[1], B = last[2], C = last[3];
        // i <= B, và đúng một trong hai: i <= A, i <= C
        res -= max(0, min(B, max(A, C)) - min(A, C));
    }
    printf("%lld\n", res);
}
