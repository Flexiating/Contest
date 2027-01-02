// Đường đi ngắn nhất - O((M + K) log + tổng bậc)
//
// Trạng thái là một cung (a, b): vừa đi từ a tới b. Từ đó sang cung (b, c) nếu
// bộ (a, b, c) không bị cấm. Chạy BFS trên các trạng thái.
//
// Để khỏi xét lại: với mỗi đỉnh b giữ danh sách các c chưa được thăm qua cung
// (b, c). Khi xử lí (a, b), mỗi c hoặc được thăm và bị bỏ khỏi danh sách, hoặc
// bị cấm với (a, b) và giữ lại. Mỗi bộ cấm chỉ làm mất công một lần.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;

    vector<vector<int>> chuaTham(n + 1);

    for (int i = 0; i < m; i++) {
        int x, y;
        cin >> x >> y;

        chuaTham[x].push_back(y);
        chuaTham[y].push_back(x);
    }

    // Nhiều cạnh cùng nối hai đỉnh thì chỉ cần giữ một.
    for (auto &v : chuaTham) {
        sort(v.begin(), v.end());
        v.erase(unique(v.begin(), v.end()), v.end());
    }

    vector<array<int, 3>> cam(k);
    for (auto &[a, b, c] : cam) cin >> a >> b >> c;
    sort(cam.begin(), cam.end());

    queue<array<int, 3>> hang;   // (đỉnh trước, đỉnh đang đứng, số bước)
    hang.push({0, 1, 0});

    while (!hang.empty()) {
        auto [a, b, buoc] = hang.front();
        hang.pop();

        if (b == n) {
            cout << buoc << '\n';
            return 0;
        }

        vector<int> giuLai;

        for (int c : chuaTham[b]) {
            bool biCam = binary_search(cam.begin(), cam.end(), array<int, 3>{a, b, c});

            if (biCam) giuLai.push_back(c);
            else       hang.push({b, c, buoc + 1});
        }

        chuaTham[b] = giuLai;
    }

    cout << -1 << '\n';

    return 0;
}
