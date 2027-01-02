// Trâu: thử bỏ từng ống để tìm cầu, rồi đi từ từng cụm, O(m * (n + m) + n^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<long long> p(n + 1), gt(n + 1);
    for (int i = 1; i <= n; i++) cin >> p[i];
    vector<vector<array<int, 2>>> ke(n + 1);
    vector<array<int, 2>> e(m);
    for (int i = 0; i < m; i++) {
        auto &[u, v] = e[i];
        cin >> u >> v;
        ke[u].push_back({v, i}), ke[v].push_back({u, i});
    }

    vector<bool> cau(m);
    auto loang = [&](int s, int cam, vector<int> &mau, int c) {
        vector<int> h = {s};
        mau[s] = c;
        for (size_t i = 0; i < h.size(); i++) for (auto [v, k] : ke[h[i]]) {
            if (k != cam && !(cam < 0 && cau[k]) && !mau[v]) mau[v] = c, h.push_back(v);
        }
        return h.size();
    };
    for (int i = 0; i < m; i++) {
        vector<int> mau(n + 1);
        cau[i] = loang(1, i, mau, 1) < (size_t)n;
    }

    vector<int> mau(n + 1);
    int c = 0;
    for (int i = 1; i <= n; i++) if (!mau[i]) loang(i, -1, mau, ++c);
    for (int i = 1; i <= n; i++) gt[mau[i]] += p[i];
    vector<vector<int>> cay(c + 1);
    for (int i = 0; i < m; i++) if (cau[i]) cay[mau[e[i][0]]].push_back(mau[e[i][1]]), cay[mau[e[i][1]]].push_back(mau[e[i][0]]);

    long long kq = 0;
    for (int s = 1; s <= c; s++) {
        vector<array<long long, 3>> h = {{s, 0, gt[s]}};
        for (size_t i = 0; i < h.size(); i++) {
            auto [u, ch, t] = h[i];
            kq = max(kq, t);
            for (int v : cay[u]) if (v != ch) h.push_back({v, u, t + gt[v]});
        }
    }
    cout << kq << '\n';
    return 0;
}
