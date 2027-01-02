// SAI: độ dài đường đi có thể tới 10^14 nhưng lưu trong biến int.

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
        ke[b].push_back({a, c});
    }

    vector<int> xa(n + 1, 2147483647);
    set<pair<int, int>> h = {{0, s}};
    vector<char> xong(n + 1, 0);
    xa[s] = 0;

    while (!h.empty()) {
        int u = h.begin()->second;
        h.erase(h.begin());
        if (xong[u]) continue;
        xong[u] = 1;

        for (auto [v, c] : ke[u]) {
            int d = (int)((unsigned)xa[u] + c);
            if (!xong[v] && d < xa[v]) xa[v] = d, h.insert({d, v});
        }
    }

    printf("%d\n", xa[t]);

    return 0;
}
