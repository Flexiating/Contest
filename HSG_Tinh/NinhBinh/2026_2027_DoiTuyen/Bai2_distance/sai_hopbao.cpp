// Sai: lấy nửa chu vi hình chữ nhật bao quanh các điểm.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, t;
    cin >> n;
    vector<array<long long, 4>> c(2 * n);
    auto gop = [](auto a, auto b) { return array<long long, 4>{max(a[0], b[0]), max(a[1], b[1]), max(a[2], b[2]), max(a[3], b[3])}; };
    for (int i = n; i < 2 * n; i++) {
        long long x, y;
        cin >> x >> y;
        c[i] = {x, -x, y, -y};
    }
    for (int i = n - 1; i; i--) c[i] = gop(c[2 * i], c[2 * i + 1]);
    cin >> t;
    while (t--) {
        char k;
        long long l, r, y;
        cin >> k >> l >> r;
        if (k == 'U') {
            cin >> y;
            c[l += n] = {r, -r, y, -y};
            while (l /= 2) c[l] = gop(c[2 * l], c[2 * l + 1]);
        } else {
            array<long long, 4> s;
            s.fill(-1e18);
            for (l += n, r += n + 1; l < r; l /= 2, r /= 2) {
                if (l & 1) s = gop(s, c[l++]);
                if (r & 1) s = gop(s, c[--r]);
            }
            cout << s[0] + s[1] + s[2] + s[3] << '\n';
        }
    }
    return 0;
}
