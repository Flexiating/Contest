// Lời giải trâu: từ mỗi đỉnh, đi sâu dần và dừng khi gặp lại một loại nhãn.

#include <bits/stdc++.h>
using namespace std;

int n, m;
long long dem = 0;
vector<vector<pair<int, int>>> ke;
vector<bool> daCo;

void di(int u, int cha, int soCanh) {
    if (soCanh == m) {
        dem++;
        return;
    }

    for (auto [v, c] : ke[u]) {
        if (v == cha || daCo[c]) continue;

        daCo[c] = true;
        di(v, u, soCanh + 1);
        daCo[c] = false;
    }
}

int main() {
    cin >> n >> m;

    ke.resize(n + 1);
    daCo.assign(m + 1, false);

    for (int i = 1; i < n; i++) {
        int u, v, c;
        cin >> u >> v >> c;
        ke[u].push_back({v, c});
        ke[v].push_back({u, c});
    }

    for (int u = 1; u <= n; u++) di(u, 0, 0);

    cout << dem / 2 << endl;    // mỗi hành trình được đếm theo hai chiều

    return 0;
}
