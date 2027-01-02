// Cây khung chứa cạnh - cây khung nhỏ nhất và nhảy nhị phân, O((n + m) log n)
//
// Gọi W là tổng trọng số cây khung nhỏ nhất. Muốn bắt buộc có cạnh (u, v, w), ta thêm cạnh đó
// vào cây rồi bỏ cạnh nặng nhất trên đường đi từ u tới v trong cây. Kết quả là
//   W + w - (cạnh nặng nhất trên đường đi).
// Nếu cạnh đã thuộc cây thì cạnh nặng nhất chính là nó, kết quả vẫn là W.

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200005;
const int LOG = 18;

int cha[LOG][MAXN];
int nangNhat[LOG][MAXN];
int doSau[MAXN];
int goc[MAXN];
vector<pair<int, int>> ke[MAXN];

int timGoc(int x) {
    while (goc[x] != x) {
        goc[x] = goc[goc[x]];
        x = goc[x];
    }

    return x;
}

int canhNangNhat(int u, int v) {
    int ketQua = 0;

    if (doSau[u] < doSau[v]) swap(u, v);

    for (int j = LOG - 1; j >= 0; j--) {
        if (doSau[u] - (1 << j) >= doSau[v]) {
            ketQua = max(ketQua, nangNhat[j][u]);
            u = cha[j][u];
        }
    }

    if (u == v) return ketQua;

    for (int j = LOG - 1; j >= 0; j--) {
        if (cha[j][u] != cha[j][v]) {
            ketQua = max({ketQua, nangNhat[j][u], nangNhat[j][v]});
            u = cha[j][u];
            v = cha[j][v];
        }
    }

    return max({ketQua, nangNhat[0][u], nangNhat[0][v]});
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<array<int, 3>> canh(m);    // (trọng số, u, v)
    for (auto &[w, u, v] : canh) cin >> u >> v >> w;

    vector<array<int, 3>> daSap = canh;
    sort(daSap.begin(), daSap.end());

    for (int i = 1; i <= n; i++) goc[i] = i;

    long long tong = 0;

    for (auto [w, u, v] : daSap) {
        int x = timGoc(u);
        int y = timGoc(v);
        if (x == y) continue;

        goc[x] = y;
        tong += w;
        ke[u].push_back({v, w});
        ke[v].push_back({u, w});
    }

    // Duyệt cây theo chiều rộng từ đỉnh 1
    vector<int> hangDoi = {1};
    cha[0][1] = 1;

    for (size_t i = 0; i < hangDoi.size(); i++) {
        int u = hangDoi[i];

        for (auto [v, w] : ke[u]) {
            if (v == cha[0][u]) continue;

            cha[0][v] = u;
            nangNhat[0][v] = w;
            doSau[v] = doSau[u] + 1;
            hangDoi.push_back(v);
        }
    }

    for (int j = 1; j < LOG; j++) {
        for (int u = 1; u <= n; u++) {
            int giua = cha[j - 1][u];

            cha[j][u] = cha[j - 1][giua];
            nangNhat[j][u] = max(nangNhat[j - 1][u], nangNhat[j - 1][giua]);
        }
    }

    for (auto [w, u, v] : canh) {
        cout << tong + w - canhNangNhat(u, v) << '\n';
    }

    return 0;
}
