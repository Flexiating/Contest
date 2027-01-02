// SAI: bắt hai đoạn liền nhau phải có điểm chung, trong khi [1, 3] và [4, 6] đã phủ
// mọi điểm nguyên từ 1 tới 6.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    scanf("%d", &n);

    vector<pair<int, int>> d(n);
    for (auto &[l, r] : d) scanf("%d %d", &l, &r);
    sort(d.begin(), d.end());

    scanf("%d", &q);

    while (q--) {
        int a, b, dem = 0, xa = -1, i = 0;
        scanf("%d %d", &a, &b);

        int toi = a;
        bool dau = true;

        while (dau || toi < b) {
            while (i < n && d[i].first <= toi) xa = max(xa, d[i++].second);
            if (xa < toi || (!dau && xa == toi)) { dem = -1; break; }
            toi = xa;
            dau = false;
            dem++;
        }

        printf("%d\n", dem);
    }

    return 0;
}
