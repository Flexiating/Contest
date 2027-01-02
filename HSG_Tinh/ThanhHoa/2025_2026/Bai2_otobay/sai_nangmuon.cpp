// Sai: khi k = 1 chỉ thử nâng ngay trước chướng ngại vật cao nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<long long> h(n + 1);
    long long tong = 0, caoNhat = 0;
    int viTri = 1;

    for (int i = 1; i <= n; i++) {
        cin >> h[i];
        tong += h[i];

        if (h[i] > caoNhat) {
            caoNhat = h[i];
            viTri = i;
        }
    }

    long long dapAn = caoNhat * n;

    if (k == -1) {
        int i = 1;
        while (i <= n && h[i] <= h[1]) i++;

        dapAn = h[1] * (i - 1) + caoNhat * (n - i + 1);
    }

    if (k == 1) {
        long long caoDau = 0;
        for (int i = 1; i < viTri; i++) caoDau = max(caoDau, h[i]);

        dapAn = caoDau * (viTri - 1) + caoNhat * (n - viTri + 1);
    }

    cout << dapAn - tong << endl;

    return 0;
}
