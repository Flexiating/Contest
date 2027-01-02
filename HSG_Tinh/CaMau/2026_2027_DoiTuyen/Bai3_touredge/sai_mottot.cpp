// SAI: coi đảo cung từ nhóm đầu sang nhóm j luôn gộp các nhóm 1..j, và đảo cung bên trong không đổi gì.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, p;
    cin >> n >> p;
    vector<string> a(n);
    vector<pair<int, int>> b(n);
    for (int i = 0; i < n; i++) cin >> a[i], b[i] = {-(int) count(a[i].begin(), a[i].end(), '+'), i};
    sort(b.begin(), b.end());
    vector<int> cuoi(n), c(n + 1);
    long long t = 0;
    for (int i = 0, d = 0; i < n; i++) {
        t -= b[i].first;
        long long m = i + 1;
        if (t == m * (m - 1) / 2 + m * (n - m)) { for (; d <= i; d++) cuoi[b[d].second] = m; }
    }
    int k = cuoi[b[0].second];
    for (int u = 0; u < n; u++) for (int v = 0; v < n; v++) if (a[u][v] == '+') c[cuoi[u] == k ? cuoi[v] : k]++;
    cout << k << '\n';
    for (int i = p ? 1 : k + 1; i <= n; i++) cout << c[i] << ' ';
    cout << '\n';
}
