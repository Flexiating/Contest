// Sai: bỏ qua mọi ống nối về đỉnh cha, nên coi hai ống song song là cầu.

#include <bits/stdc++.h>
using namespace std;

int n, m, dem;
vector<int> ke[200005], cay[200005];
long long p[200005], gt[200005], kq;
int tt[200005], low[200005], cum[200005], cha[200005];
vector<int> st;

void dfs(int u) {
    tt[u] = low[u] = ++dem;
    st.push_back(u);
    for (int v : ke[u]) {
        if (v == cha[u]) continue;
        if (!tt[v]) cha[v] = u, dfs(v), low[u] = min(low[u], low[v]);
        else low[u] = min(low[u], tt[v]);
    }
    if (low[u] == tt[u]) {
        for (int v = 0; v != u;) v = st.back(), st.pop_back(), cum[v] = u, gt[u] += p[v];
    }
}

long long di(int c, int tr) {
    long long a = 0, b = 0;
    for (int v : cay[c]) if (v != tr) {
        long long x = di(v, c);
        if (x > a) swap(a, x);
        b = max(b, x);
    }
    kq = max(kq, a + b + gt[c]);
    return a + gt[c];
}

int main() {
    scanf("%d %d", &n, &m);
    for (int i = 1; i <= n; i++) scanf("%lld", p + i);
    while (m--) {
        int u, v;
        scanf("%d %d", &u, &v);
        ke[u].push_back(v), ke[v].push_back(u);
    }
    dfs(1);
    for (int u = 2; u <= n; u++) if (cum[u] == u) cay[u].push_back(cum[cha[u]]), cay[cum[cha[u]]].push_back(u);
    di(1, 0);
    printf("%lld\n", kq);
    return 0;
}
