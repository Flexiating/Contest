// Trò chơi - Dijkstra trên các ô phát sáng, O(k log k)
//
// Từ một ô bất kì tới ô phát sáng (r, c): chỉ cần đi tới hàng r hoặc tới cột c rồi nhảy, nên chi phí là
// min(|x - r|, |y - c|).
//
// Giữa các ô phát sáng, chi phí |r1 - r2| tách được thành các bước giữa hai ô liền nhau khi xếp theo hàng; tương tự với cột.
// Vì vậy chỉ cần nối các ô liền nhau trong hai thứ tự này rồi chạy Dijkstra.
//
// Từ vị trí ban đầu hoặc từ một ô phát sáng tới góc, đi bộ tốn khoảng cách Manhattan. Nếu góc là ô phát sáng thì nó cũng là
// một đỉnh của đồ thị nên đã được tính.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n;
    int k;
    long long x, y;
    cin >> n >> k >> x >> y;

    auto toiGoc = [&](long long r, long long c) { return min(r - 1, n - r) + min(c - 1, n - c); };

    vector<array<long long, 2>> o(k);
    for (auto &p : o) cin >> p[0] >> p[1];

    vector<vector<pair<int, long long>>> ke(k);
    vector<int> thuTu(k);
    iota(thuTu.begin(), thuTu.end(), 0);

    for (int chieu = 0; chieu < 2; chieu++) {
        sort(thuTu.begin(), thuTu.end(), [&](int i, int j) { return o[i][chieu] < o[j][chieu]; });

        for (int i = 1; i < k; i++) {
            int u = thuTu[i - 1], v = thuTu[i];
            long long w = o[v][chieu] - o[u][chieu];

            ke[u].push_back({v, w});
            ke[v].push_back({u, w});
        }
    }

    vector<long long> d(k);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> hang;

    for (int i = 0; i < k; i++) {
        d[i] = min(llabs(x - o[i][0]), llabs(y - o[i][1]));
        hang.push({d[i], i});
    }

    long long ketQua = toiGoc(x, y);

    while (!hang.empty()) {
        auto [chiPhi, u] = hang.top();
        hang.pop();
        if (chiPhi != d[u]) continue;

        ketQua = min(ketQua, chiPhi + toiGoc(o[u][0], o[u][1]));

        for (auto [v, w] : ke[u]) {
            if (chiPhi + w < d[v]) {
                d[v] = chiPhi + w;
                hang.push({d[v], v});
            }
        }
    }

    cout << ketQua << '\n';

    return 0;
}
