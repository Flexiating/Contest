// SAI: luôn làm như q = 2 và chia cả giữa hai điểm có cùng toạ độ, làm hai hình chạm nhau.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int c, q;
    cin >> c >> q;

    while (c--) {
        int n;
        cin >> n;

        vector<array<long long, 2>> p(n);
        for (auto &[x, y] : p) cin >> x >> y;

        long long kq = LLONG_MAX;

        for (int t = 0; t < 2; t++) {
            sort(p.begin(), p.end());

            vector<long long> dau(n + 1, 0), cuoi(n + 1, 0);
            for (int l = 0; l < 2; l++) {
                long long a = 4e18, b = -4e18, d = 4e18, e = -4e18;
                for (int i = 0; i < n; i++) {
                    auto [x, y] = p[l ? n - 1 - i : i];
                    a = min(a, x), b = max(b, x), d = min(d, y), e = max(e, y);
                    (l ? cuoi[n - 1 - i] : dau[i + 1]) = max(b - a, e - d);
                }
            }

            for (int i = 0; i <= n; i++) kq = min(kq, max(dau[i], cuoi[i]));
            for (auto &[x, y] : p) swap(x, y);
        }

        cout << kq << '\n';
    }

    return 0;
}
