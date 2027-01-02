// Trâu: lần lượt lấy đơn vị hàng xong sớm nhất bằng hàng đợi ưu tiên.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long m;
    cin >> n >> m;

    vector<long long> t(n), c(n);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> hang;

    for (int i = 0; i < n; i++) {
        long long s;
        cin >> s >> t[i] >> c[i];
        if (c[i] > 0) hang.push({s + t[i], i});
    }

    long long ketQua = -1;
    while (m--) {
        if (hang.empty()) {
            cout << -1 << '\n';
            return 0;
        }

        auto [gio, i] = hang.top();
        hang.pop();
        ketQua = gio;
        if (--c[i] > 0) hang.push({gio + t[i], i});
    }

    cout << ketQua << '\n';
    return 0;
}
