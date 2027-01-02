// Lời giải trâu: với mỗi câu hỏi, tìm đường có giá trị nhỏ nhất là lớn nhất bằng Dijkstra.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> a(n * n);
    for (int &x : a) cin >> x;

    while (q--) {
        int x, y, u, v;
        cin >> x >> y >> u >> v;

        int s = (x - 1) * n + y - 1, t = (u - 1) * n + v - 1;

        vector<int> d(n * n, 0);
        priority_queue<pair<int, int>> hang;
        d[s] = a[s];
        hang.push({a[s], s});

        while (!hang.empty()) {
            auto [w, o] = hang.top();
            hang.pop();

            if (o == t) break;
            if (w < d[o]) continue;

            for (int b : {o - n, o + n, o % n ? o - 1 : -1, o % n < n - 1 ? o + 1 : -1}) {
                if (b < 0 || b >= n * n) continue;

                int moi = min(w, a[b]);

                if (moi > d[b]) {
                    d[b] = moi;
                    hang.push({moi, b});
                }
            }
        }

        cout << d[t] << '\n';
    }

    return 0;
}
