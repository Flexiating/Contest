// Bảo vệ môi trường - O(N + M)
//
// Đếm đỉnh khớp và cạnh cầu bằng một lần duyệt theo chiều sâu. vao[u] là thứ tự
// thăm, thap[u] là thứ tự nhỏ nhất tới được từ cây con của u khi dùng thêm một cạnh
// ngược. Với con v của u:
//   - thap[v] > vao[u]: cạnh (u, v) là cầu;
//   - thap[v] >= vao[u]: bỏ u thì cây con của v bị tách ra, trừ khi u là gốc;
//     gốc là khớp khi có từ hai con trở lên.

#include <bits/stdc++.h>
using namespace std;

vector<vector<pair<int, int>>> ke;   // (đỉnh kề, số hiệu cạnh)
vector<int> vao, thap;
int dem = 0, soKhop = 0, soCau = 0;

void duyet(int u, int canhVao) {
    vao[u] = thap[u] = ++dem;

    int soCon = 0;
    bool laKhop = false;

    for (auto [v, canh] : ke[u]) {
        if (canh == canhVao) continue;

        if (vao[v]) {
            thap[u] = min(thap[u], vao[v]);
            continue;
        }

        soCon++;
        duyet(v, canh);
        thap[u] = min(thap[u], thap[v]);

        if (thap[v] > vao[u]) soCau++;
        if (canhVao != 0 && thap[v] >= vao[u]) laKhop = true;
    }

    if (canhVao == 0 && soCon >= 2) laKhop = true;
    if (laKhop) soKhop++;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    ke.resize(n + 1);
    vao.assign(n + 1, 0);
    thap.assign(n + 1, 0);

    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;

        ke[u].push_back({v, i});
        ke[v].push_back({u, i});
    }

    for (int u = 1; u <= n; u++) {
        if (!vao[u]) duyet(u, 0);
    }

    cout << soKhop << ' ' << soCau << '\n';

    return 0;
}
