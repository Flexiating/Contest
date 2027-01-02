// Lời giải trâu: với mỗi lồng, thử mọi cầu đi ra (hoặc dừng) sao cho không hai cầu vào
// cùng một lồng.

#include <bits/stdc++.h>
using namespace std;

int n, nhieuNhat = 0;
vector<vector<int>> ke;
vector<char> daToi;

void thu(int u, int soCau) {
    if (u == n) {
        nhieuNhat = max(nhieuNhat, soCau);
        return;
    }

    thu(u + 1, soCau);

    for (int v : ke[u]) {
        if (daToi[v]) continue;
        daToi[v] = 1;
        thu(u + 1, soCau + 1);
        daToi[v] = 0;
    }
}

int main() {
    cin >> n;

    if (n > 20) return 1;

    ke.resize(n);
    daToi.assign(n, 0);

    for (auto &ds : ke) {
        int k;
        cin >> k;
        ds.resize(k);
        for (int &v : ds) cin >> v;
    }

    thu(0, 0);

    cout << n - nhieuNhat << endl;

    return 0;
}
