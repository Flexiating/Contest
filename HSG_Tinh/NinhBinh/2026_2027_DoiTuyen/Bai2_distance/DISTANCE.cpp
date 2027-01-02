// Khoảng cách - cây phân đoạn trên x + y và x - y, O((N + T) log N)
//
// Khoảng cách Manhattan bằng max(|u1 - u2|, |v1 - v2|) với u = x + y và v = x - y. Vì vậy khoảng cách lớn nhất trong một đoạn là số
// lớn hơn trong hai hiệu: max u - min u và max v - min v.

#include <bits/stdc++.h>
using namespace std;

struct Nut {
    long long maxU = LLONG_MIN, minU = LLONG_MAX, maxV = LLONG_MIN, minV = LLONG_MAX;
};

Nut gop(const Nut &a, const Nut &b) {
    return {max(a.maxU, b.maxU), min(a.minU, b.minU), max(a.maxV, b.maxV), min(a.minV, b.minV)};
}

Nut tuDiem(long long x, long long y) {
    return {x + y, x + y, x - y, x - y};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<Nut> cay(2 * n);
    for (int i = 0; i < n; i++) {
        long long x, y;
        cin >> x >> y;
        cay[n + i] = tuDiem(x, y);
    }
    for (int i = n - 1; i >= 1; i--) cay[i] = gop(cay[2 * i], cay[2 * i + 1]);

    int t;
    cin >> t;
    while (t--) {
        char loai;
        cin >> loai;

        if (loai == 'U') {
            long long i, x, y;
            cin >> i >> x >> y;

            i += n;
            cay[i] = tuDiem(x, y);
            for (i /= 2; i >= 1; i /= 2) cay[i] = gop(cay[2 * i], cay[2 * i + 1]);
        } else {
            int l, r;
            cin >> l >> r;

            Nut tong;
            for (l += n, r += n + 1; l < r; l /= 2, r /= 2) {
                if (l % 2 == 1) tong = gop(tong, cay[l++]);
                if (r % 2 == 1) tong = gop(tong, cay[--r]);
            }

            cout << max(tong.maxU - tong.minU, tong.maxV - tong.minV) << '\n';
        }
    }

    return 0;
}
