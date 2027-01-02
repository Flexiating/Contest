// Trâu: thử mọi cặp điểm trong đoạn, O(N^2) cho mỗi câu hỏi.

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
            long long kq = 0;
            cin >> r;
            for (int i = l; i <= r; i++) for (int j = l; j < i; j++) kq = max(kq, llabs(p[i][0] - p[j][0]) + llabs(p[i][1] - p[j][1]));
            cout << kq << '\n';
        }
    }
    return 0;
}
