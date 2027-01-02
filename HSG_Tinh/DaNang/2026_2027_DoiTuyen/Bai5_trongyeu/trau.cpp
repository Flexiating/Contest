// Lời giải trâu: bỏ từng cạnh rồi tìm các vùng liên thông, sau đó xét mọi truy vấn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m;

    vector<pair<int, int>> canh(m);
    for (auto &[u, v] : canh) cin >> u >> v;

    cin >> k;

    vector<pair<int, int>> hoi(k);
    for (auto &[s, l] : hoi) cin >> s >> l;

    vector<int> dapAn(k, 0);

    for (int bo = 0; bo < m; bo++) {
        vector<int> nhom(n + 1);
        iota(nhom.begin(), nhom.end(), 0);

        function<int(int)> tim = [&](int x) { return nhom[x] == x ? x : nhom[x] = tim(nhom[x]); };

        for (int i = 0; i < m; i++)
            if (i != bo) nhom[tim(canh[i].first)] = tim(canh[i].second);

        for (int i = 0; i < k; i++) dapAn[i] += tim(hoi[i].first) != tim(hoi[i].second);
    }

    for (int x : dapAn) cout << x << '\n';

    return 0;
}
