// SAI: coi gốc của lần duyệt nào cũng là đỉnh khớp như đỉnh thường.

#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> ke;
vector<int> a, l;
int d, k, b;
void f(int u, int p) {
    a[u] = l[u] = ++d;
    bool x = false;
    for (int v : ke[u]) { if (v == p) continue; if (a[v]) { l[u] = min(l[u], a[v]); continue; } f(v, u); l[u] = min(l[u], l[v]); b += l[v] > a[u]; x |= l[v] >= a[u]; }
    k += x;
}
int main() {
    int n, m;
    cin >> n >> m;
    ke.resize(n + 1), a.resize(n + 1), l.resize(n + 1);
    for (int u, v; m--; ) cin >> u >> v, ke[u].push_back(v), ke[v].push_back(u);
    for (int u = 1; u <= n; u++) if (!a[u]) f(u, 0);
    cout << k << ' ' << b << '\n';
}
