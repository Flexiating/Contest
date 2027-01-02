// Trâu: thử mọi độ cao đầu, mọi độ cao sau và mọi vị trí nâng.
// Độ cao chỉ cần lấy trong các giá trị h.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;

    vector<long long> h(n);
    for (auto &x : h) cin >> x;

    long long dapAn = LLONG_MAX;

    for (long long dau : h) {
        if (k == -1 && dau != h[0]) continue;

        for (long long sau : h) {
            if (sau < dau) continue;
            if (k == 0 && sau != dau) continue;

            for (int viTri = 0; viTri <= n; viTri++) {
                if (k == -1 && viTri == 0 && sau != dau) continue;

                long long tong = 0;
                bool ok = true;

                for (int i = 0; i < n && ok; i++) {
                    long long cao = i < viTri ? dau : sau;

                    if (cao < h[i]) ok = false;
                    tong += cao - h[i];
                }

                if (ok) dapAn = min(dapAn, tong);
            }
        }
    }

    cout << dapAn << endl;

    return 0;
}
