// SAI: coi đường đi của bóng là cả đường thẳng, không phải một tia.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<double> x(n), y(n), r(n), d(n), g(n);
    for (int i = 0; i < n; i++) cin >> x[i] >> y[i] >> r[i];
    double a, b, h = 0, l = 0, PI = acos(-1.0);
    cin >> a >> b;
    for (int i = 0; i < n; i++) d[i] = hypot(x[i] - a, y[i] - b), g[i] = atan2(y[i] - b, x[i] - a), h = max(h, d[i] - r[i]);
    auto ok = [&](double R) {
        vector<pair<double, int>> e;
        int c = 0, m = 0;
        for (int i = 0; i < n; i++) {
            if (d[i] <= R + r[i]) continue;
            m++;
            double w = asin((R + r[i]) / d[i]), u = fmod(g[i] - w + 4 * PI, PI), v = fmod(g[i] + w + 4 * PI, PI);
            e.push_back({u, -1}), e.push_back({v, 1});
            if (u > v) c++;
        }
        sort(e.begin(), e.end());
        if (c >= m) return true;
        for (auto [p, t] : e) if ((c -= t) >= m) return true;
        return false;
    };
    if (ok(0)) h = 0;
    for (int t = 0; t < 60 && h - l > 1e-6; t++) { double c = (l + h) / 2; if (ok(c)) h = c; else l = c; }
    printf("%.7f\n", h);
}
