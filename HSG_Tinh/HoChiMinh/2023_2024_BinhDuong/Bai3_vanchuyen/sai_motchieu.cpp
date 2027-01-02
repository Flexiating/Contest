// SAI: coi mỗi tuyến chỉ đi được một chiều từ a tới b.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, s, t;
    scanf("%d %d %d %d", &n, &m, &s, &t);

    vector<vector<pair<int, int>>> ke(n + 1);
    while (m--) {
        int a, b, c;
        scanf("%d %d %d", &a, &b, &c);
        ke[a].push_back({b, c});
    }

    vector<long long> xa(n + 1, 1e18);
    set<pair<long long, int>> h = {{0, s}};
    xa[s] = 0;

    while (!h.empty()) {
        auto [d, u] = *h.begin();
        h.erase(h.begin());
        for (auto [v, c] : ke[u]) if (d + c < xa[v]) h.erase({xa[v], v}), xa[v] = d + c, h.insert({xa[v], v});
    }

    printf("%lld\n", xa[t]);

    return 0;
}
