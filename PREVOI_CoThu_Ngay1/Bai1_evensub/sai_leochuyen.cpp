#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static void moFile() {
    if (FILE *f = fopen("EVENSUB.INP", "r")) { fclose(f); freopen("EVENSUB.INP", "r", stdin); freopen("EVENSUB.OUT", "w", stdout); }
}
// CHẬM: nhảy theo các lần max/min thay đổi, O(n * số lần đổi), hỏng khi dãy tăng/giảm dài.
int n, a[100005], nx[100005], pv[100005];
int main() {
    moFile();
    scanf("%d", &n);
    for (int i = 0; i < n; i++) scanf("%d", a + i);
    vector<int> s;
    for (int i = n - 1; i >= 0; i--) { while (s.size() && a[s.back()] <= a[i]) s.pop_back(); nx[i] = s.empty() ? n : s.back(); s.push_back(i); }
    s.clear();
    for (int i = n - 1; i >= 0; i--) { while (s.size() && a[s.back()] >= a[i]) s.pop_back(); pv[i] = s.empty() ? n : s.back(); s.push_back(i); }
    ll r = 0;
    for (int i = 0; i < n; i++) {
        int M = i, N = i, j = i;
        while (j < n) { int k = min(nx[M], pv[N]); if (!((a[M] ^ a[N]) & 1)) r += k - j; j = k; if (j < n) { if (nx[M] == j) M = j; if (pv[N] == j) N = j; } }
    }
    printf("%lld\n", r);
}
