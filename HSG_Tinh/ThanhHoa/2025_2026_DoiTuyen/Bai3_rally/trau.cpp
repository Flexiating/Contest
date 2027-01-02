// Trâu: đi hết đường từ u tới v rồi ghép từng kí tự.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    string chu;
    cin >> n >> q >> chu;

    vector<vector<int>> ke(n + 1);

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        ke[u].push_back(v);
        ke[v].push_back(u);
    }

    vector<int> cha(n + 1, 0), sau(n + 1, 0), hangDoi = {1};

    for (size_t i = 0; i < hangDoi.size(); i++) {
        int u = hangDoi[i];

        for (int v : ke[u]) {
            if (v == cha[u]) continue;
            cha[v] = u;
            sau[v] = sau[u] + 1;
            hangDoi.push_back(v);
        }
    }

    while (q--) {
        int u, v;
        string a;
        cin >> u >> v >> a;

        string dau, cuoi;

        while (u != v) {
            if (sau[u] >= sau[v]) {
                dau += chu[u - 1];
                u = cha[u];
            } else {
                cuoi += chu[v - 1];
                v = cha[v];
            }
        }

        dau += chu[u - 1];
        reverse(cuoi.begin(), cuoi.end());
        dau += cuoi;

        size_t khop = 0;

        for (char c : dau) {
            if (khop < a.size() && a[khop] == c) khop++;
        }

        cout << (khop == a.size() ? "YES" : "NO") << '\n';
    }

    return 0;
}
