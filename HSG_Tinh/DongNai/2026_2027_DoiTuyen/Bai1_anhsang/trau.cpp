// Lễ hội ánh sáng - lời giải trâu O(N^3 log N): thử tâm là trung điểm của mọi cặp.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<pair<int, int>> p(n);
    for (auto &[x, y] : p) cin >> x >> y;
    set<pair<int, int>> s(p.begin(), p.end());

    int kq = n;

    for (int i = 0; i < n; i++)
        for (int j = i; j < n; j++) {
            int x = p[i].first + p[j].first, y = p[i].second + p[j].second, them = 0;
            for (auto [u, v] : p) them += !s.count({x - u, y - v});
            kq = min(kq, them);
        }

    cout << kq << '\n';
}
