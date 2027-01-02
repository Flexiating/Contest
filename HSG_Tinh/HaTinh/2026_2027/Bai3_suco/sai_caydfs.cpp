// Sai: coi mọi con của w trong cây DFS đều bị tách khi xóa w, quên các cạnh ngược.

#include <bits/stdc++.h>
using namespace std;

int n, m, q, dem;
vector<int> ke[50005], con[50005];
int vao[50005], ra[50005];

void dfs(int u) {
    vao[u] = ++dem;
    for (int v : ke[u]) if (!vao[v]) con[u].push_back(v), dfs(v);
    ra[u] = dem;
}

int main() {
    scanf("%d %d %d", &n, &m, &q);
    while (m--) {
        int u, v;
        scanf("%d %d", &u, &v);
        ke[u].push_back(v), ke[v].push_back(u);
    }
    dfs(1);

    while (q--) {
        int u, v, w, k;
        scanf("%d %d %d %d", &u, &v, &w, &k);
        auto phan = [&](int x) {
            for (int c : con[w]) if (vao[c] <= vao[x] && vao[x] <= ra[c]) return c;
            return 0;
        };
        printf("%d\n", u != w && v != w && phan(u) == phan(v));
    }
    return 0;
}
