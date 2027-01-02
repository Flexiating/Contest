// Sai: không tính các con gà nằm đúng trên cạnh.

#include <bits/stdc++.h>
using namespace std;

typedef pair<long long, long long> D;

long long X(D a, D b, D c) {
    return (b.first - a.first) * (c.second - a.second) - (b.second - a.second) * (c.first - a.first);
}

int main() {
    int n, k, dem = 0;
    cin >> n;
    vector<D> p(n), h[2];
    for (auto &[x, y] : p) cin >> x >> y;
    sort(p.begin(), p.end());
    for (int s = 0; s < 2; s++) for (auto d : p) {
        auto &b = h[s];
        while (b.size() > 1 && (s ? -1 : 1) * X(b[b.size() - 2], b.back(), d) <= 0) b.pop_back();
        b.push_back(d);
    }
    cin >> k;
    while (k--) {
        D d;
        cin >> d.first >> d.second;
        bool ok = p[0] < d && d < p.back();
        for (int s = 0; s < 2 && ok; s++) {
            int i = upper_bound(h[s].begin(), h[s].end(), d) - h[s].begin();
            ok = (s ? -1 : 1) * X(h[s][i - 1], h[s][i], d) > 0;
        }
        dem += ok;
    }
    cout << dem << '\n';
    return 0;
}
