// Cứu hộ - Dijkstra, cây đường đi ngắn nhất và cây Fenwick, O(m log n + q log n)
//
// Dijkstra từ S cho khoảng cách ngắn nhất. Cha của v là thành phố kề u có số hiệu nhỏ nhất thỏa dist[u] + w = dist[v].
//
// Gọi T(u) là tổng hàng trên đường từ S tới u. Thêm x vào u làm T tăng x với mọi đỉnh trong cây con của u, đó là một đoạn liên
// tiếp theo thứ tự Euler, nên dùng cây Fenwick cộng đoạn và hỏi điểm. Với c là tổ tiên chung gần nhất của u và v, tổng trên
// đường đi là T(u) + T(v) - 2 T(c) + hang[c].

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, s, q;
    cin >> n >> m >> s >> q;

    vector<vector<pair<int, int>>> ke(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        ke[u].push_back({v, w});
        ke[v].push_back({u, w});
    }

    vector<long long> dist(n + 1, LLONG_MAX);
    vector<int> thuTu;   // theo khoảng cách tăng dần, cha luôn đứng trước con
    vector<bool> xong(n + 1, false);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> hangDoi;

    dist[s] = 0;
    hangDoi.push({0, s});
    while (!hangDoi.empty()) {
        auto [d, u] = hangDoi.top();
        hangDoi.pop();
        if (xong[u]) continue;

        xong[u] = true;
        thuTu.push_back(u);

        for (auto [v, w] : ke[u]) {
            if (d + w < dist[v]) {
                dist[v] = d + w;
                hangDoi.push({dist[v], v});
            }
        }
    }

    int soMuc = 1;
    while ((1 << soMuc) <= n) soMuc++;

    vector<vector<int>> toTien(soMuc, vector<int>(n + 1, 0));
    vector<int> sau(n + 1, 0), soDinh(n + 1, 1), vao(n + 1, 0), viTriCon(n + 1, 0);

    for (int v : thuTu) {
        if (v == s) continue;

        int cha = n + 1;
        for (auto [u, w] : ke[v]) {
            if (dist[u] + w == dist[v]) cha = min(cha, u);
        }

        toTien[0][v] = cha;
        sau[v] = sau[cha] + 1;
        for (int b = 1; b < soMuc; b++) toTien[b][v] = toTien[b - 1][toTien[b - 1][v]];
    }

    for (int i = n - 1; i > 0; i--) soDinh[toTien[0][thuTu[i]]] += soDinh[thuTu[i]];

    vao[s] = 1;
    viTriCon[s] = 2;
    for (int v : thuTu) {
        if (v == s) continue;

        int cha = toTien[0][v];
        vao[v] = viTriCon[cha];
        viTriCon[cha] += soDinh[v];
        viTriCon[v] = vao[v] + 1;
    }

    vector<long long> cay(n + 2, 0), hang(n + 1, 0);
    auto cong = [&](int i, long long x) {
        for (; i <= n; i += i & -i) cay[i] += x;
    };
    auto tongTuGoc = [&](int u) {
        long long t = 0;
        for (int i = vao[u]; i > 0; i -= i & -i) t += cay[i];
        return t;
    };
    auto toTienChung = [&](int u, int v) {
        if (sau[u] < sau[v]) swap(u, v);
        for (int b = 0; b < soMuc; b++) if ((sau[u] - sau[v]) >> b & 1) u = toTien[b][u];
        if (u == v) return u;

        for (int b = soMuc - 1; b >= 0; b--) {
            if (toTien[b][u] != toTien[b][v]) {
                u = toTien[b][u];
                v = toTien[b][v];
            }
        }
        return toTien[0][u];
    };

    while (q--) {
        int loai, u, x;
        cin >> loai >> u >> x;

        if (loai == 1) {
            hang[u] += x;
            cong(vao[u], x);
            cong(vao[u] + soDinh[u], -x);
        } else {
            int c = toTienChung(u, x);
            cout << tongTuGoc(u) + tongTuGoc(x) - 2 * tongTuGoc(c) + hang[c] << '\n';
        }
    }

    return 0;
}
