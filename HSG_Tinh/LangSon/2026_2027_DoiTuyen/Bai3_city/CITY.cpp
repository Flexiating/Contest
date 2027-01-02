// Hai trạm phát điện - cây khung nhỏ nhất và cạnh lớn nhất trên đường đi, O(M log M + N^2 + Q)
//
// Coi như A và B đã được nối với nhau bằng một đường chi phí 0. Cây khung nhỏ nhất của đồ thị mới là cây khung nhỏ nhất ban
// đầu, thêm đường chi phí 0 và bỏ đi cạnh lớn nhất trên đường đi từ A tới B trong cây.
//
// Với N <= 4000, duyệt cây từ mỗi thành phố để tính trước cạnh lớn nhất tới mọi thành phố khác.

#include <bits/stdc++.h>
using namespace std;

struct DuongDay {
    int u, v, w;
};

vector<int> cha;

int goc(int u) {
    while (cha[u] != u) u = cha[u] = cha[cha[u]];
    return u;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<DuongDay> duong(m);
    for (DuongDay &d : duong) cin >> d.u >> d.v >> d.w;
    sort(duong.begin(), duong.end(), [](const DuongDay &a, const DuongDay &b) { return a.w < b.w; });

    cha.resize(n + 1);
    iota(cha.begin(), cha.end(), 0);

    vector<vector<pair<int, int>>> ke(n + 1);
    long long tong = 0;

    for (const DuongDay &d : duong) {
        int a = goc(d.u), b = goc(d.v);
        if (a == b) continue;

        cha[a] = b;
        tong += d.w;
        ke[d.u].push_back({d.v, d.w});
        ke[d.v].push_back({d.u, d.w});
    }

    vector<vector<int>> lonNhat(n + 1, vector<int>(n + 1, -1));
    for (int s = 1; s <= n; s++) {
        vector<int> &f = lonNhat[s];
        vector<int> hang = {s};
        f[s] = 0;

        for (int i = 0; i < (int)hang.size(); i++) {
            int u = hang[i];
            for (auto [v, w] : ke[u]) {
                if (f[v] != -1) continue;
                f[v] = max(f[u], w);
                hang.push_back(v);
            }
        }
    }

    int q;
    cin >> q;
    while (q--) {
        int a, b;
        cin >> a >> b;
        cout << tong - lonNhat[a][b] << '\n';
    }

    return 0;
}
