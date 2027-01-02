// SAI: tìm vùng liên thông của cả đồ thị rồi mới bỏ các đỉnh lớn hơn K.

#include <bits/stdc++.h>
using namespace std;

vector<int> cha;
int goc(int u) { return cha[u] == u ? u : cha[u] = goc(cha[u]); }

int main() {
    int n, m;
    scanf("%d %d", &n, &m);

    vector<int> x(m);
    for (int &u : x) scanf("%d", &u);

    cha.resize(n + 1);
    iota(cha.begin(), cha.end(), 0);

    for (int u : x) {
        int v;
        scanf("%d", &v);
        cha[goc(u)] = goc(v);
    }

    vector<vector<int>> ds(n + 1);
    for (int u = 1; u <= n; u++) ds[goc(u)].push_back(u);

    int q;
    scanf("%d", &q);

    while (q--) {
        int k, v;
        scanf("%d %d", &k, &v);

        for (int u : ds[goc(v)]) {
            if (u > k) break;
            printf("%d ", u);
        }
        puts("");
    }

    return 0;
}
