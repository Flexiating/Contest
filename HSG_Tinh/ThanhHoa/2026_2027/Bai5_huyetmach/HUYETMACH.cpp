// Đường huyết mạch - Dijkstra hai đầu và quét các khoảng thời gian, O(m log m)
//
// Gọi d1[v] là thời gian ngắn nhất từ 1 tới v, dn[v] là thời gian ngắn nhất từ v tới n. Đường
// u - v nằm trên một cách đi ngắn nhất khi d1[u] + w + dn[v] = d1[n].
//
// Người đi theo cách ngắn nhất ở trên đường đó đúng trong khoảng thời gian (d1[u], d1[v]).
// Con đường là huyết mạch khi trong khoảng đó không thể ở trên con đường nào khác, tức là
// khoảng của nó không giao với khoảng của con đường nào khác.
//
// Sắp các khoảng theo đầu trái. Một khoảng đứng riêng khi đầu trái của nó không nhỏ hơn mọi
// đầu phải phía trước, và đầu phải của nó không lớn hơn đầu trái của khoảng kế tiếp.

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
        auto [x, u] = hang.top();
        hang.pop();

        if (x > d[u]) continue;

        for (auto [v, w] : ke[u]) {
            if (d[v] > x + w) {
                d[v] = x + w;
                hang.push({d[v], v});
            }
        }
    }

    return d;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    ke.resize(n + 1);

    vector<array<int, 3>> duong(m);

    for (auto &[u, v, w] : duong) {
        cin >> u >> v >> w;
        ke[u].push_back({v, w});
        ke[v].push_back({u, w});
    }

    vector<long long> d1 = dijkstra(1), dn = dijkstra(n);

    vector<array<long long, 3>> khoang;    // (đầu trái, đầu phải, số hiệu đường)

    for (int i = 0; i < m; i++) {
        auto [u, v, w] = duong[i];
        if (d1[u] > d1[v]) swap(u, v);

        if (d1[u] + w + dn[v] == d1[n]) khoang.push_back({d1[u], d1[v], i + 1});
    }

    sort(khoang.begin(), khoang.end());

    vector<int> dapAn;
    long long phaiNhat = 0;

    for (size_t i = 0; i < khoang.size(); i++) {
        auto [trai, phai, id] = khoang[i];

        bool rieng = trai >= phaiNhat;
        if (i + 1 < khoang.size() && khoang[i + 1][0] < phai) rieng = false;

        if (rieng) dapAn.push_back(id);
        phaiNhat = max(phaiNhat, phai);
    }

    sort(dapAn.begin(), dapAn.end());

    cout << dapAn.size() << '\n';
    for (size_t i = 0; i < dapAn.size(); i++) cout << dapAn[i] << " \n"[i + 1 == dapAn.size()];

    return 0;
}
