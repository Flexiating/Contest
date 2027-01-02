// Chậm: với mỗi đầu trái, kéo đầu phải và cập nhật mặt nạ, O(n^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n, dapAn = 0;
        cin >> n;

        vector<int> a(n);
        for (int &x : a) cin >> x;

        for (int l = 0; l < n; l++) {
            int matNa = 0;

            for (int r = l; r < n; r++) {
                matNa ^= 1 << a[r];
                if (__builtin_popcount(matNa) == 1) dapAn = max(dapAn, (r - l) / 2);
            }
        }

        cout << dapAn << '\n';
    }

    return 0;
}
