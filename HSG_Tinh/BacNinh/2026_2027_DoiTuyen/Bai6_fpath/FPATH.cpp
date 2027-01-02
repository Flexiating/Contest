// Vị trí trú ẩn - đường đi ngắn nhất qua mọi nhân chứng, O((n + m) log n)
//
// Nếu một đường đi ngắn nhất qua cả k nơi có nhân chứng thì hai nơi ngoài cùng p, q là cặp xa nhau nhất trong k nơi đó. Lấy
// một nơi bất kì, nơi xa nó nhất trong k nơi là một đầu p; nơi xa p nhất là đầu q.
//
// Bỏ phần đường trước p đi thì đường còn lại vẫn là ngắn nhất. Vậy y là chỗ trú ẩn được nếu có đường ngắn nhất từ p tới y
// qua đủ k nơi (khi y nằm về phía q), hoặc từ q tới y qua đủ k nơi (khi y nằm về phía p).
//
// Khi chạy Dijkstra từ p, tính thêm dem[v] là số nơi có nhân chứng nhiều nhất trên một đường ngắn nhất từ p tới v.

#include <bits/stdc++.h>
using namespace std;

const long long VO_CUNG = 4e18;

int n, m, k;
vector<vector<pair<int, int>>> ke;
vector<bool> nhanChung;

void dijkstra(int nguon, vector<long long> &d, vector<int> &dem) {
    d.assign(n + 1, VO_CUNG);
    dem.assign(n + 1, 0);

    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> hang;
    d[nguon] = 0;
    hang.push({0, nguon});

    while (!hang.empty()) {
        auto [x, u] = hang.top();
        hang.pop();
        if (x != d[u]) continue;

        // Mọi đường ngắn nhất tới u đều đã được xét vì các con đường có độ dài dương.
        if (nhanChung[u]) dem[u]++;

        for (auto [v, w] : ke[u]) {
            if (x + w < d[v]) {
                d[v] = x + w;
                dem[v] = dem[u];
                hang.push({d[v], v});
            } else if (x + w == d[v]) {
                dem[v] = max(dem[v], dem[u]);
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m >> k;

    vector<int> noi(k);
    nhanChung.assign(n + 1, false);
    for (int &u : noi) {
        cin >> u;
        nhanChung[u] = true;
    }

    ke.resize(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        ke[u].push_back({v, w});
        ke[v].push_back({u, w});
    }

    vector<long long> d;
    vector<int> tuP, tuQ;

    auto xaNhat = [&]() {
        return *max_element(noi.begin(), noi.end(), [&](int a, int b) { return d[a] < d[b]; });
    };

    dijkstra(noi[0], d, tuP);
    int p = xaNhat();

    dijkstra(p, d, tuP);
    int q = xaNhat();

    dijkstra(q, d, tuQ);

    vector<int> ketQua;
    for (int y = 1; y <= n; y++) {
        if (tuP[y] == k || tuQ[y] == k) ketQua.push_back(y);
    }

    cout << ketQua.size() << '\n';
    for (int y : ketQua) cout << y << ' ';
    if (!ketQua.empty()) cout << '\n';

    return 0;
}
