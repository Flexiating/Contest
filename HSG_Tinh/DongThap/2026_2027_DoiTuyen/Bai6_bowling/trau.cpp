// Bóng bowling - lời giải trâu O(N^3): hướng tốt nhất hoặc đi thẳng tới một ki, hoặc là
// hướng mà hai ki đòi hỏi cùng một bán kính; tìm các hướng đó bằng chia đôi.

#include <bits/stdc++.h>
using namespace std;

typedef long double ld;
int n;
vector<ld> x, y, r;
ld X, Y;

ld can(int i, ld g) {   // bán kính cần để chạm ki i khi ném theo góc g
    ld a = x[i] - X, b = y[i] - Y, t = a * cosl(g) + b * sinl(g);
    ld k = t < 0 ? hypotl(a, b) : fabsl(a * sinl(g) - b * cosl(g));
    return max((ld) 0, k - r[i]);
}

ld tat(ld g) { ld m = 0; for (int i = 0; i < n; i++) m = max(m, can(i, g)); return m; }

int main() {
    cin >> n;
    x.resize(n), y.resize(n), r.resize(n);
    for (int i = 0; i < n; i++) cin >> x[i] >> y[i] >> r[i];
    cin >> X >> Y;

    const ld PI = acosl(-1.0L);
    vector<ld> moc;   // giữa hai mốc liên tiếp, mỗi hàm can(i, .) đơn điệu

    for (int i = 0; i < n; i++) {
        ld g = atan2l(y[i] - Y, x[i] - X);
        for (int k = -2; k <= 2; k++) { ld h = g + k * PI / 2; while (h < 0) h += 2 * PI; while (h >= 2 * PI) h -= 2 * PI; moc.push_back(h); }
        ld d = hypotl(x[i] - X, y[i] - Y);
        if (d > r[i]) for (int k : {-1, 1}) { ld h = g + k * asinl(r[i] / d); while (h < 0) h += 2 * PI; while (h >= 2 * PI) h -= 2 * PI; moc.push_back(h); }
    }

    moc.push_back(0), moc.push_back(2 * PI);
    sort(moc.begin(), moc.end());

    ld kq = 1e30L;
    for (ld g : moc) kq = min(kq, tat(g));

    for (size_t t = 0; t + 1 < moc.size(); t++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < i; j++) {
                ld a = moc[t] + 1e-15L, b = moc[t + 1] - 1e-15L;
                if (b - a < 1e-14L) continue;
                auto f = [&](ld g) { return can(i, g) - can(j, g); };
                bool am = f(a) < 0;
                if (am == (f(b) < 0)) continue;
                for (int l = 0; l < 70; l++) { ld c = (a + b) / 2; if ((f(c) < 0) == am) a = c; else b = c; }
                kq = min(kq, tat(a));
            }

    cout << fixed << setprecision(9) << kq << '\n';
}
