// Sai: chỉ tìm về một phía, quên rằng nghi phạm có thể đi theo chiều ngược lại.

#include <bits/stdc++.h>
using namespace std;

int n, m, k;
vector<pair<int, int>> ke[200005];
bool can[200005];
long long d[200005];
int dem[200005];

void chay(int s) {
    fill(d, d + n + 1, 4e18), fill(dem, dem + n + 1, 0);
    set<pair<long long, int>> h = {{d[s] = 0, s}};
    while (!h.empty()) {
        auto [x, u] = *h.begin();
        h.erase(h.begin());
        dem[u] += can[u];
        for (auto [v, w] : ke[u]) {
            if (x + w < d[v]) h.erase({d[v], v}), d[v] = x + w, dem[v] = dem[u], h.insert({d[v], v});
            else if (x + w == d[v]) dem[v] = max(dem[v], dem[u]);
        }
    }
}

int main() {
    scanf("%d %d %d", &n, &m, &k);
    vector<int> a(k);
    for (int &u : a) scanf("%d", &u), can[u] = true;
    while (m--) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);
        ke[u].push_back({v, w}), ke[v].push_back({u, w});
    }
    chay(a[0]);
    chay(*max_element(a.begin(), a.end(), [](int x, int y) { return d[x] < d[y]; }));
    vector<int> kq;
    for (int i = 1; i <= n; i++) if (dem[i] == k) kq.push_back(i);
    printf("%d\n", (int)kq.size());
    for (int y : kq) printf("%d ", y);
    return 0;
}
