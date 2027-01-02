// Trâu: thử mọi cách đặt tường rồi mô phỏng.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, D, T;
    cin >> n >> D >> T;

    vector<long long> t(n);
    for (auto &x : t) cin >> x;

    int dapAn = n;

    for (int tuong = 0; tuong < (1 << (n - 1)); tuong++) {
        if (__builtin_popcount(tuong) != D) continue;

        int soQuanDo = 0;
        long long luc = LLONG_MAX / 2;    // thời điểm quân trước đổ

        for (int i = 0; i < n; i++) {
            bool coTuong = i > 0 && (tuong >> (i - 1) & 1);

            luc = coTuong || i == 0 ? t[i] : min(t[i], luc + 1);
            if (luc <= T) soQuanDo++;
        }

        dapAn = min(dapAn, soQuanDo);
    }

    cout << dapAn << endl;

    return 0;
}
