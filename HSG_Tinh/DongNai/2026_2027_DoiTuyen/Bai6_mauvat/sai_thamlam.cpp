// SAI: mỗi chặng lấy ngay mẫu đầu tiên còn lấy được.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, kq = 0;
    cin >> n >> m;
    vector<double> x(n + m), y(n + m);
    for (int i = 0; i < n + m; i++) cin >> x[i] >> y[i];
    vector<int> u(m);
    auto d = [&](int i, int j) { return hypot(x[i] - x[j], y[i] - y[j]); };
    for (int i = 0; i + 1 < n; i++)
        for (int j = 0; j < m; j++)
            if (!u[j] && d(i, n + j) + d(n + j, i + 1) <= 2 * d(i, i + 1) + 1e-9) { u[j] = 1, kq++; break; }
    cout << kq << '\n';
}
