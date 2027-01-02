// SAI: chỉ cấm ở cuối từ, quên các từ cấm là đuôi của trạng thái hiện tại.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<array<int, 26>> g(1);
    vector<int> x(1);
    while (m--) { string t; cin >> t; int u = 0; for (char c : t) { if (!g[u][c - 'a']) g[u][c - 'a'] = g.size(), g.push_back({}), x.push_back(0); u = g[u][c - 'a']; } x[u] = 1; }
    vector<int> f(g.size());
    queue<int> q;
    for (int v : g[0]) if (v) q.push(v);
    while (!q.empty()) { int u = q.front(); q.pop(); for (int c = 0; c < 26; c++) if (int v = g[u][c]) f[v] = g[f[u]][c], q.push(v); else g[u][c] = g[f[u]][c]; }
    vector<long long> d(g.size());
    d[0] = 1;
    while (n--) { vector<long long> e(g.size()); for (size_t u = 0; u < g.size(); u++) if (d[u]) for (int v : g[u]) if (!x[v]) e[v] = (e[v] + d[u]) % 1000000007; d = e; }
    cout << accumulate(d.begin(), d.end(), 0LL) % 1000000007 << '\n';
}
