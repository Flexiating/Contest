// Đường đi an toàn - gộp nhóm rồi tìm đường ngắn nhất, O(m log m)
//
// Bước 1: thêm các cạnh theo độ nguy hiểm tăng dần tới khi 1 và n nối được với nhau. Độ nguy
// hiểm P của cạnh cuối cùng chính là mức nhỏ nhất có thể.
//
// Bước 2: chỉ giữ các cạnh có độ nguy hiểm không quá P, tìm đường có tổng trọng số nhỏ nhất
// bằng thuật toán Dijkstra.

#include <bits/stdc++.h>
using namespace std;

vector<int> nhom;

int tim(int x) {
    while (nhom[x] != x) x = nhom[x] = nhom[nhom[x]];

    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    struct Canh {
        long long p, w;
        int u, v;
    };

    vector<Canh> canh(m);
    for (Canh &c : canh) cin >> c.u >> c.v >> c.p >> c.w;

    sort(canh.begin(), canh.end(), [](const Canh &a, const Canh &b) { return a.p < b.p; });

    nhom.resize(n + 1);
    iota(nhom.begin(), nhom.end(), 0);

    long long mucNguyHiem = 0;

    for (const Canh &c : canh) {
        if (tim(1) == tim(n)) break;

        nhom[tim(c.u)] = tim(c.v);
        mucNguyHiem = c.p;
    }

    vector<vector<pair<int, long long>>> ke(n + 1);

    for (const Canh &c : canh) {
        if (c.p > mucNguyHiem) break;

        ke[c.u].push_back({c.v, c.w});
        ke[c.v].push_back({c.u, c.w});
    }

    vector<long long> d(n + 1, LLONG_MAX);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> hang;

    d[1] = 0;
    hang.push({0, 1});

    while (!hang.empty()) {
        auto [khoangCach, u] = hang.top();
        hang.pop();

        if (khoangCach != d[u]) continue;

        for (auto [v, w] : ke[u]) {
            if (khoangCach + w < d[v]) {
                d[v] = khoangCach + w;
                hang.push({d[v], v});
            }
        }
    }

    cout << mucNguyHiem << ' ' << d[n] << endl;

    return 0;
}
