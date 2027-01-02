// Sai: khi tìm cầu thì bỏ qua mọi cạnh về đỉnh cha, nên coi hai cạnh trùng nhau là cầu.

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int n, m, dem = 0;
vector<int> ke[N];
int cha[N], sau[N], vao[N], thapNhat[N], viTriKe[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;

    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        ke[u].push_back(v);
        ke[v].push_back(u);
    }

    vector<int> nganXep = {1};
    vao[1] = thapNhat[1] = ++dem;

    while (!nganXep.empty()) {
        int u = nganXep.back();

        if (viTriKe[u] == (int)ke[u].size()) {
            nganXep.pop_back();
            if (u != 1) thapNhat[cha[u]] = min(thapNhat[cha[u]], thapNhat[u]);
            continue;
        }

        int v = ke[u][viTriKe[u]++];
        if (v == cha[u]) continue;

        if (vao[v]) {
            thapNhat[u] = min(thapNhat[u], vao[v]);
            continue;
        }

        vao[v] = thapNhat[v] = ++dem;
        cha[v] = u;
        sau[v] = sau[u] + 1;
        nganXep.push_back(v);
    }

    int k;
    cin >> k;

    while (k--) {
        int s, l, kq = 0;
        cin >> s >> l;

        while (s != l) {
            if (sau[s] < sau[l]) swap(s, l);

            kq += thapNhat[s] == vao[s];
            s = cha[s];
        }

        cout << kq << '\n';
    }

    return 0;
}
