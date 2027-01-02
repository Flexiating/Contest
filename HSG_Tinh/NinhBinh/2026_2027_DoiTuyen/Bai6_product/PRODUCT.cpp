// Tích chia hết - quy hoạch động trên cây theo ước của M, O(N * D^2) với D là số ước của M
//
// Chỉ cần biết ước chung lớn nhất của tích các trọng số với M. Nếu hai đoạn đường có ước chung là a và b thì tích của cả đường chia
// hết cho M khi và chỉ khi a * b chia hết cho M.
//
// Gọi f[u][d] là số đỉnh trong cây con của u mà đường đi từ u tới đó có ước chung bằng ước thứ d. Khi ghép thêm một con vào u, mỗi
// cặp (đỉnh đã có, đỉnh trong cây con mới) là một đường đi qua u. Số M không quá 500 có nhiều nhất 24 ước.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<pair<int, int>>> ke(n + 1);
    for (int i = 1; i < n; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        w = __gcd(w, m);
        ke[u].push_back({v, w});
        ke[v].push_back({u, w});
    }

    vector<int> uoc, soUoc(m + 1, -1);
    for (int d = 1; d <= m; d++) {
        if (m % d == 0) {
            soUoc[d] = uoc.size();
            uoc.push_back(d);
        }
    }
    int soLuong = uoc.size();

    // nhan[a][b]: số hiệu của gcd(uoc[a] * uoc[b], m).
    vector<vector<int>> nhan(soLuong, vector<int>(soLuong));
    for (int a = 0; a < soLuong; a++) {
        for (int b = 0; b < soLuong; b++) nhan[a][b] = soUoc[__gcd(uoc[a] * uoc[b], m)];
    }

    vector<int> cha(n + 1, 0), canhCha(n + 1, 0), thuTu = {1};
    for (int i = 0; i < (int)thuTu.size(); i++) {
        int u = thuTu[i];
        for (auto [v, w] : ke[u]) {
            if (v == cha[u]) continue;
            cha[v] = u;
            canhCha[v] = soUoc[w];
            thuTu.push_back(v);
        }
    }

    vector<vector<int>> f(n + 1, vector<int>(soLuong, 0));
    for (int u = 1; u <= n; u++) f[u][0] = 1;   // đường đi từ u tới chính nó có tích bằng 1

    long long ketQua = 0;
    for (int i = n - 1; i > 0; i--) {
        int v = thuTu[i], u = cha[v];

        vector<int> tuCon(soLuong, 0);
        for (int d = 0; d < soLuong; d++) tuCon[nhan[d][canhCha[v]]] += f[v][d];

        for (int a = 0; a < soLuong; a++) {
            if (tuCon[a] == 0) continue;
            for (int b = 0; b < soLuong; b++) {
                if (nhan[a][b] == soLuong - 1) ketQua += 1LL * tuCon[a] * f[u][b];
            }
        }

        for (int d = 0; d < soLuong; d++) f[u][d] += tuCon[d];
    }

    cout << ketQua << '\n';

    return 0;
}
