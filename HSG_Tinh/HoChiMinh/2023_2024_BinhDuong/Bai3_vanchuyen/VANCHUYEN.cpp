// Vận chuyển - Dijkstra, O((n + m) log n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, s, t;
    cin >> n >> m >> s >> t;

    vector<vector<pair<int, int>>> ke(n + 1);    // (trung tâm kề, độ dài)

    while (m--) {
        int a, b, c;
        cin >> a >> b >> c;

        ke[a].push_back({b, c});
        ke[b].push_back({a, c});
    }

    vector<long long> xa(n + 1, LLONG_MAX);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> hangDoi;

    xa[s] = 0;
    hangDoi.push({0, s});

    while (!hangDoi.empty()) {
        auto [d, u] = hangDoi.top();
        hangDoi.pop();

        if (d > xa[u]) continue;    // đã có đường ngắn hơn tới u

        for (auto [v, c] : ke[u]) {
            if (d + c < xa[v]) {
                xa[v] = d + c;
                hangDoi.push({xa[v], v});
            }
        }
    }

    cout << xa[t] << endl;

    return 0;
}
