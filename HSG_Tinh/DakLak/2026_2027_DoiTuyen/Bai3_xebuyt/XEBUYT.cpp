// Tuyến xe buýt - Dijkstra và quy hoạch động trên đường đi rẻ nhất, O(m log n)
//
// Gọi du[x], dv[x] là chi phí từ u, từ v tới x. Khi đi từ u tới v, phần đi miễn phí là một đoạn
// liền của đường s -> t: vào ở x, ra ở y. Chi phí là du[x] + dv[y].
//
// Xét các nút theo ds tăng dần (chi phí từ s). Cạnh a -> b nằm trên một đường rẻ nhất khi
// ds[a] + c + dt[b] = ds[t]. Trên các cạnh đó, truyền đi:
//   - u_[x]: du nhỏ nhất trên một đường từ s tới x;
//   - v_[x]: dv nhỏ nhất trên một đường từ s tới x;
//   - f[x]: kết quả tốt nhất khi đoạn miễn phí kết thúc trước hoặc tại x.
// Có thể đi đoạn miễn phí theo cả hai chiều nên xét cả hai cách ghép.

#include <bits/stdc++.h>
using namespace std;

const long long VO_CUNG = LLONG_MAX / 4;

int n, m;
vector<vector<pair<int, int>>> ke;

vector<long long> dijkstra(int goc) {
    vector<long long> d(n + 1, VO_CUNG);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> hang;

    d[goc] = 0;
    hang.push({0, goc});

    while (!hang.empty()) {
        auto [x, a] = hang.top();
        hang.pop();

        if (x > d[a]) continue;

        for (auto [b, c] : ke[a]) {
            if (d[b] > x + c) {
                d[b] = x + c;
                hang.push({d[b], b});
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

    vector<long long> ds = dijkstra(s), dt = dijkstra(t), du = dijkstra(u), dv = dijkstra(v);

    vector<int> thuTu(n);
    iota(thuTu.begin(), thuTu.end(), 1);
    sort(thuTu.begin(), thuTu.end(), [&](int a, int b) { return ds[a] < ds[b]; });

    vector<long long> uNho = du, vNho = dv;
    long long dapAn = du[v];

    for (int a : thuTu) {
        if (ds[a] + dt[a] != ds[t]) continue;

        // uNho[a], vNho[a] đã xét mọi nút phía trước trên đường rẻ nhất.
        dapAn = min({dapAn, uNho[a] + dv[a], vNho[a] + du[a]});

        for (auto [b, c] : ke[a]) {
            if (ds[a] + c + dt[b] != ds[t]) continue;

            uNho[b] = min(uNho[b], uNho[a]);
            vNho[b] = min(vNho[b], vNho[a]);
        }
    }

    cout << dapAn << endl;

    return 0;
}
