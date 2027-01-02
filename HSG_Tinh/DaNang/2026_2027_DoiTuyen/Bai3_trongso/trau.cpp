// Lời giải trâu: mỗi thao tác đi lần lượt qua từng cạnh trên đường đi, O(n * m).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<vector<array<int, 3>>> ke(n);

    for (int i = 1; i < n; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        ke[u].push_back({v, i, w});
        ke[v].push_back({u, i, w});
    }

    vector<int> cha(n, -1), sau(n, 0), duoi(n, 0), hang = {0};
    vector<long long> trongSo(n, 0);

    for (int i = 0; i < (int)hang.size(); i++) {
        int u = hang[i];

        for (auto [v, id, w] : ke[u]) {
            if (v == cha[u]) continue;

            cha[v] = u;
            sau[v] = sau[u] + 1;
            duoi[id] = v;
            trongSo[v] = w;
            hang.push_back(v);
        }
    }

    int m;
    cin >> m;

    while (m--) {
        string loai;
        int a, b;
        cin >> loai >> a >> b;

        if (loai == "C") {
            trongSo[duoi[a]] = b;
            continue;
        }

        long long kq = 0;

        while (a != b) {
            if (sau[a] < sau[b]) swap(a, b);

            if (loai == "N")
                trongSo[a] = -trongSo[a];
            else
                kq += trongSo[a];

            a = cha[a];
        }

        if (loai == "SUM") cout << kq << '\n';
    }

    return 0;
}
