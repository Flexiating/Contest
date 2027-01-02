// Sai: luôn tính diện tích phần được phủ ít nhất một lần.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> y;
    vector<array<int, 4>> e;
    while (n--) {
        int a, b, c, d;
        cin >> a >> b >> c >> d;
        y.push_back(b), y.push_back(d);
        e.push_back({a, b, d, 1}), e.push_back({c, b, d, -1});
    }
    sort(y.begin(), y.end());
    y.erase(unique(y.begin(), y.end()), y.end());
    sort(e.begin(), e.end());
    int m = y.size();
    vector<int> dem(4 * m), dai(4 * m);
    function<void(int, int, int, int, int, int)> them = [&](int v, int l, int r, int a, int b, int d) {
        if (y[r] <= a || b <= y[l]) return;
        if (a <= y[l] && y[r] <= b) dem[v] += d;
        else them(2 * v, l, (l + r) / 2, a, b, d), them(2 * v + 1, (l + r) / 2, r, a, b, d);
        dai[v] = dem[v] ? y[r] - y[l] : r - l == 1 ? 0 : dai[2 * v] + dai[2 * v + 1];
    };
    long long kq = 0;
    for (size_t i = 0; i < e.size(); i++) {
        if (i) kq += 1LL * dai[1] * (e[i][0] - e[i - 1][0]);
        them(1, 0, m - 1, e[i][1], e[i][2], e[i][3]);
    }
    cout << kq << '\n';
    return 0;
}
