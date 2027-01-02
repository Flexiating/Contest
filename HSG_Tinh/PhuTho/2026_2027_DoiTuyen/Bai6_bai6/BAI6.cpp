// Trò chơi - Dijkstra có điều kiện mở khóa, O((N + M) log N)
//
// Với mỗi thành phố v, giữ den[v] là thời điểm sớm nhất có robot tới sát v và mo[v] là thời điểm phá xong các trạm phát của v đã
// biết. Robot vào được v ở thời điểm max(den[v], mo[v]), khi cả hai điều kiện đã đủ: có robot tới và mọi trạm phát đều bị phá.
//
// Thứ tự vào các thành phố theo thời gian tăng dần như trong Dijkstra. Khi vào u ở thời điểm t: cập nhật các thành phố kề theo cạnh
// đi ra từ u, và phá các trạm phát đặt ở u. Thành phố nào hết trạm phát mà đã có robot tới thì được đưa vào hàng đợi.

#include <bits/stdc++.h>
using namespace std;

const long long VO_CUNG = 4e18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<pair<int, int>>> ke(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        ke[u].push_back({v, w});
    }

    vector<int> conTram(n + 1);
    vector<vector<int>> duocBaoVe(n + 1);   // duocBaoVe[u]: các thành phố có trạm phát đặt ở u
    for (int v = 1; v <= n; v++) {
        cin >> conTram[v];
        for (int i = 0; i < conTram[v]; i++) {
            int u;
            cin >> u;
            duocBaoVe[u].push_back(v);
        }
    }

    vector<long long> den(n + 1, VO_CUNG), mo(n + 1, 0);
    vector<bool> daVao(n + 1, false);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> hangDoi;

    den[1] = 0;
    hangDoi.push({0, 1});

    while (!hangDoi.empty()) {
        auto [t, u] = hangDoi.top();
        hangDoi.pop();
        if (daVao[u]) continue;
        daVao[u] = true;

        if (u == n) {
            cout << t << '\n';
            return 0;
        }

        for (auto [v, w] : ke[u]) {
            if (t + w >= den[v]) continue;
            den[v] = t + w;
            if (conTram[v] == 0) hangDoi.push({max(den[v], mo[v]), v});
        }

        for (int v : duocBaoVe[u]) {
            conTram[v]--;
            mo[v] = t;   // thời điểm vào các thành phố tăng dần nên t là lớn nhất
            if (conTram[v] == 0 && den[v] < VO_CUNG) hangDoi.push({max(den[v], mo[v]), v});
        }
    }

    return 0;
}
