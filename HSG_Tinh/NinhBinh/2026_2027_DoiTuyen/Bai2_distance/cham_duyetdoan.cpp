// Chậm: với mỗi câu hỏi, duyệt lại cả đoạn, O(N * T).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, t;
    cin >> n;
    vector<array<long long, 2>> p(n);
    for (auto &[x, y] : p) cin >> x >> y;
    cin >> t;
    while (t--) {
        char c;
        int l, r;
        cin >> c >> l;
        if (c == 'U') cin >> p[l][0] >> p[l][1];
        else {
            long long a = -4e18, b = 4e18, d = a, e = b;
            cin >> r;
            for (int i = l; i <= r; i++) {
                long long u = p[i][0] + p[i][1], v = p[i][0] - p[i][1];
                a = max(a, u), b = min(b, u), d = max(d, v), e = min(e, v);
            }
            cout << max(a - b, d - e) << '\n';
        }
    }
    return 0;
}
