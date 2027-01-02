// Trâu: với mỗi câu hỏi, thử mọi đường đi không lặp lại trạm.

#include <bits/stdc++.h>
using namespace std;

int n;
long long totNhat;
vector<vector<pair<int, long long>>> ke;
vector<bool> tham;

void thu(int u, int dich, int conLai, long long tong) {
    if (u == dich) {
        totNhat = min(totNhat, tong);
        return;
    }

    if (conLai == 0) return;
    tham[u] = true;

    for (auto [v, t] : ke[u]) {
        if (!tham[v]) thu(v, dich, conLai - 1, tong + t);
    }

    tham[u] = false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m;
    cin >> n >> m;

    ke.resize(n + 1);
    tham.assign(n + 1, false);

    while (m--) {
        int a, b, t;
        cin >> a >> b >> t;
        ke[a].push_back({b, t});
    }

    int k, q;
    cin >> k >> q;

    while (q--) {
        int c, d;
        cin >> c >> d;

        totNhat = LLONG_MAX;
        thu(c, d, k, 0);

        cout << (totNhat == LLONG_MAX ? -1 : totNhat) << '\n';
    }

    return 0;
}
