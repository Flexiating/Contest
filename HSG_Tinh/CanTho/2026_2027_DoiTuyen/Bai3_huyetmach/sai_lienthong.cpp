// SAI: chỉ xét thành phần liên thông chứa đỉnh 1.

#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> ke;
vector<int> vao, thap;
int dem, kq;

int dfs(int u, int p) {
    vao[u] = thap[u] = ++dem;
    int xa = 0;
    for (int v : ke[u]) {
        if (v == p) continue;
        if (vao[v]) { thap[u] = min(thap[u], vao[v]); continue; }
        int t = dfs(v, u);
        thap[u] = min(thap[u], thap[v]);
        t += thap[v] > vao[u];
        kq = max(kq, xa + t), xa = max(xa, t);
    }
    return xa;
}

int main() {
    int n, m;
    cin >> n >> m;
    ke.resize(n + 1), vao.resize(n + 1), thap = vao;
    for (int i = 0, u, v; i < m; i++) cin >> u >> v, ke[u].push_back(v), ke[v].push_back(u);
    dfs(1, 0);
    cout << kq << '\n';
}
