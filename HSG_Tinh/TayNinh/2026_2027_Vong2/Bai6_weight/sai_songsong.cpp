// SAI: khi tìm cầu, bỏ qua mọi cạnh về đỉnh cha nên coi cạnh song song là cầu.

#include <bits/stdc++.h>
using namespace std;

vector<vector<pair<int, int>>> ke;
vector<int> vao, thap, sau, cha;
vector<long long> s;
int dem;

void dfs(int u, int p) {
    vao[u] = thap[u] = ++dem;
    cha[u] = p, sau[u] = sau[p] + 1;
    for (auto [v, w] : ke[u]) {
        if (v == p) continue;
        if (vao[v]) thap[u] = min(thap[u], vao[v]);
        else { s[v] = w; dfs(v, u); thap[u] = min(thap[u], thap[v]); if (thap[v] <= vao[u]) s[v] = 0; }
    }
}

int main() {
    int n, m, q;
    cin >> n >> m >> q;
    ke.resize(n + 1), vao.resize(n + 1), thap = sau = cha = vao, s.resize(n + 1);
    for (int i = 0, u, v, w; i < m; i++) cin >> u >> v >> w, ke[u].push_back({v, w}), ke[v].push_back({u, w});
    dfs(1, 0);
    while (q--) {
        int u, v;
        long long t = 0;
        cin >> u >> v;
        while (u != v) { if (sau[u] < sau[v]) swap(u, v); t += s[u], u = cha[u]; }
        cout << t << '\n';
    }
}
