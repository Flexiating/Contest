// SAI: mỗi lần chọn đoạn có nhiều dữ liệu nhất trong phần còn lại.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, K;
    cin >> n >> K;

    vector<array<long long, 3>> a(n);
    for (auto &[x, g, r] : a) cin >> x >> g >> r;
    sort(a.begin(), a.end());

    vector<char> dung(n, 0);
    long long kq = 0;

    while (K--) {
        long long tot = 0;
        int l = -1, r = -1;

        for (int i = 0; i < n; i++) {
            long long g = 0, d = 0;
            for (int j = i; j < n && !dung[j]; j++) {
                g += a[j][1], d += a[j][2];
                if (d >= a[j][0] - a[i][0] && g > tot) tot = g, l = i, r = j;
            }
        }

        if (l == -1) break;
        kq += tot;
        for (int i = l; i <= r; i++) dung[i] = 1;
    }

    cout << kq << endl;

    return 0;
}
