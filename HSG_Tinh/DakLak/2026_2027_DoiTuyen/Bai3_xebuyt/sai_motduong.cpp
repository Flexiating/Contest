// Sai: chỉ xét một đường rẻ nhất từ s tới t. Đúng khi đường rẻ nhất là duy nhất.

#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<vector<pair<int, int>>> ke;
vector<int> truoc;

vector<long long> dijkstra(int goc) {
    vector<long long> d(n + 1, LLONG_MAX / 4);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> q;
    truoc.assign(n + 1, 0);
    d[goc] = 0;
    q.push({0, goc});

    while (!q.empty()) {
        auto [x, a] = q.top();
        q.pop();
        if (x > d[a]) continue;

        for (auto [b, c] : ke[a]) {
            if (d[b] > x + c) {
                d[b] = x + c;
                truoc[b] = a;
                q.push({d[b], b});
            }
        }
    }

    return d;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int s, t, u, v;
    cin >> n >> m >> s >> t >> u >> v;
    ke.resize(n + 1);

    for (int i = 0; i < m; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        ke[a].push_back({b, c});
        ke[b].push_back({a, c});
    }

    vector<long long> du = dijkstra(u), dv = dijkstra(v);
    dijkstra(s);

    long long a = LLONG_MAX, b = LLONG_MAX;

    for (int x = t; x; x = truoc[x]) {
        a = min(a, du[x]);
        b = min(b, dv[x]);
    }

    cout << min(du[v], a + b) << endl;

    return 0;
}
