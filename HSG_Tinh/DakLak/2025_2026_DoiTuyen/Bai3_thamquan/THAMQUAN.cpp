// Tham quan - hiệu trên cây, O(N log N)
//
// Đường đi từ u tới v có tổ tiên chung gần nhất z. Muốn cộng 1 cho mọi đỉnh trên đường đi, ta cộng 1 vào u và v,
// trừ 1 ở z và trừ 1 ở cha của z. Sau đó cộng dồn từ lá lên gốc.
//
// Tổ tiên chung tìm bằng phân rã nặng nhẹ.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<vector<int>> ke(n + 1);

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        ke[u].push_back(v);
        ke[v].push_back(u);
    }

    vector<int> cha(n + 1, 0), doSau(n + 1, 0), coCon(n + 1, 1);
    vector<int> conLon(n + 1, 0), dauChuoi(n + 1, 0);
    vector<int> thuTu = {1};

    for (int i = 0; i < (int)thuTu.size(); i++) {
        int u = thuTu[i];

        for (int v : ke[u]) {
            if (v == cha[u]) continue;

            cha[v] = u;
            doSau[v] = doSau[u] + 1;
            thuTu.push_back(v);
        }
    }

    coCon[0] = 0;

    for (int i = n - 1; i > 0; i--) {
        int u = thuTu[i];
        int p = cha[u];

        coCon[p] += coCon[u];
        if (coCon[u] > coCon[conLon[p]] || conLon[p] == 0) conLon[p] = u;
    }

    for (int u : thuTu) {
        dauChuoi[u] = u != 1 && conLon[cha[u]] == u ? dauChuoi[cha[u]] : u;
    }

    vector<int> dem(n + 1, 0);

    for (int i = 1; i < n; i++) {
        int u = i;
        int v = i + 1;
        dem[u]++;
        dem[v]++;

        while (dauChuoi[u] != dauChuoi[v]) {
            if (doSau[dauChuoi[u]] < doSau[dauChuoi[v]]) swap(u, v);
            u = cha[dauChuoi[u]];
        }

        int z = doSau[u] < doSau[v] ? u : v;
        dem[z]--;
        dem[cha[z]]--;    // cha của gốc là đỉnh ảo 0
    }

    for (int i = n - 1; i > 0; i--) dem[cha[thuTu[i]]] += dem[thuTu[i]];

    for (int u = 1; u <= n; u++) cout << dem[u] << '\n';

    return 0;
}
