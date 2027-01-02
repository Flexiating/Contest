// Cuộc đua tới vùng đất bí ẩn - bốn lần Dijkstra, O((N + M) log N)
//
// Với mỗi thành phố trung chuyển Z, cần:
//   - đường ngắn nhất từ U tới Z chỉ dùng đường bộ, và chỉ dùng đường sắt;
//   - đường ngắn nhất từ Z tới V chỉ dùng đường bộ, và chỉ dùng đường sắt.
// Khoảng cách tới V tính bằng Dijkstra từ V trên đồ thị đảo chiều.

#include <bits/stdc++.h>
using namespace std;

const int VO_CUNG = 1'000'000'000;

using DoThi = vector<vector<pair<int, int>>>;    // (đỉnh kề, độ dài)

vector<int> dijkstra(const DoThi &ke, int nguon) {
    vector<int> xa(ke.size(), VO_CUNG);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> hangDoi;

    xa[nguon] = 0;
    hangDoi.push({0, nguon});

    while (!hangDoi.empty()) {
        auto [d, u] = hangDoi.top();
        hangDoi.pop();

        if (d > xa[u]) continue;

        for (auto [v, w] : ke[u]) {
            if (d + w < xa[v]) {
                xa[v] = d + w;
                hangDoi.push({xa[v], v});
            }
        }
    }

    return xa;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, soCanh[2];
    cin >> n >> soCanh[0] >> soCanh[1];

    // Loại 0 là đường bộ, loại 1 là đường sắt.
    DoThi xuoi[2], nguoc[2];

    for (int loai = 0; loai < 2; loai++) {
        xuoi[loai].resize(n + 1);
        nguoc[loai].resize(n + 1);

        for (int i = 0; i < soCanh[loai]; i++) {
            int a, b, w;
            cin >> a >> b >> w;

            xuoi[loai][a].push_back({b, w});
            nguoc[loai][b].push_back({a, w});
        }
    }

    int u, v;
    cin >> u >> v;

    int totNhat = VO_CUNG;

    for (int loai = 0; loai < 2; loai++) {
        vector<int> tuU = dijkstra(xuoi[loai], u);
        vector<int> toiV = dijkstra(nguoc[1 - loai], v);

        for (int z = 1; z <= n; z++) {
            if (z != u && z != v) totNhat = min(totNhat, tuU[z] + toiV[z]);
        }
    }

    cout << totNhat << endl;

    return 0;
}
