// Sai: coi mọi trạm có cùng khoảng [L, R] như trạm 2.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;

    vector<long long> x(n), a(n);
    for (auto &v : x) cin >> v;
    for (auto &v : a) cin >> v;
    long long l, r;
    cin >> l >> r;

    vector<long long> f(n, -1);
    f[0] = 0;
    long long ketQua = -1;

    while (k--) {
        vector<long long> g(n, -1);
        deque<int> q;
        for (int j = 1, i = 0; j < n; j++) {
            for (; x[j] - x[i] >= l; i++) {
                while (!q.empty() && f[q.back()] <= f[i]) q.pop_back();
                q.push_back(i);
            }
            while (!q.empty() && x[j] - x[q.front()] > r) q.pop_front();
            if (!q.empty() && f[q.front()] >= 0) g[j] = f[q.front()] + a[j];
        }
        f = g;
        ketQua = max(ketQua, f[n - 1]);
    }

    cout << ketQua << '\n';
    return 0;
}
