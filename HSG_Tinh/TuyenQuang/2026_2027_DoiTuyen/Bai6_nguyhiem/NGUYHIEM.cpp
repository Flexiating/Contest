// Nguy hiểm - chặt nhị phân và BFS 0-1, O((n + m) log m)
//
// Với một mức X, mỗi con đường nguy hiểm hơn X phải dùng một lệnh dịch chuyển. Tìm số lệnh ít nhất để đi từ s tới t bằng BFS trên
// đồ thị có trọng số 0 và 1. Mức X đạt được khi số lệnh không quá k, và X càng lớn thì càng dễ, nên chặt nhị phân trên 0 và các độ
// nguy hiểm đã sắp xếp.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k, s, t;
    cin >> n >> m >> k >> s >> t;

    vector<vector<pair<int, int>>> ke(n + 1);
    vector<int> muc = {0};
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        ke[u].push_back({v, w});
        ke[v].push_back({u, w});
        muc.push_back(w);
    }
    sort(muc.begin(), muc.end());
    muc.erase(unique(muc.begin(), muc.end()), muc.end());

    auto diDuoc = [&](int x) {
        vector<int> soLenh(n + 1, INT_MAX);
        deque<int> hangDoi = {s};
        soLenh[s] = 0;

        while (!hangDoi.empty()) {
            int u = hangDoi.front();
            hangDoi.pop_front();

            for (auto [v, w] : ke[u]) {
                int them = w > x ? 1 : 0;
                if (soLenh[u] + them >= soLenh[v]) continue;

                soLenh[v] = soLenh[u] + them;
                if (them == 0) hangDoi.push_front(v);
                else hangDoi.push_back(v);
            }
        }

        return soLenh[t] <= k;
    };

    if (!diDuoc(muc.back())) {
        cout << -1 << '\n';
        return 0;
    }

    int thap = 0, cao = muc.size() - 1;
    while (thap < cao) {
        int giua = (thap + cao) / 2;

        if (diDuoc(muc[giua])) cao = giua;
        else thap = giua + 1;
    }

    cout << muc[thap] << '\n';

    return 0;
}
