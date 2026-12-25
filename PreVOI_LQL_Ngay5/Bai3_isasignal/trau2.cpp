// O(n^2): sau mỗi lần đặt, siết lại cận trên và cận dưới của mọi trạm bằng hai lượt quét.
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr); int T; cin >> T;
    while (T--) { int n; cin >> n; vector<long long> H(n), L(n, 1), d(n); vector<int> p(n), x(n);
        for (auto &v : H) cin >> v; for (int i = 0; i + 1 < n; i++) cin >> d[i]; for (auto &v : p) cin >> v; for (auto &v : x) cin >> v;
        auto relax = [&]() { for (int i = 1; i < n; i++) H[i] = min(H[i], H[i-1] + d[i-1]), L[i] = max(L[i], L[i-1] - d[i-1]);
            for (int i = n - 2; i >= 0; i--) H[i] = min(H[i], H[i+1] + d[i]), L[i] = max(L[i], L[i+1] - d[i]); };
        relax(); for (int k = 0; k < n; k++) { int i = p[k] - 1; if (x[k]) H[i] = L[i]; else L[i] = H[i]; relax(); }
        for (int i = 0; i < n; i++) cout << L[i] << (i + 1 < n ? ' ' : '\n'); }
}
