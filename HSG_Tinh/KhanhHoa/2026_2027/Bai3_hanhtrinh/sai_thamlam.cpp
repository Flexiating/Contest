// Sai: chỉ mua áo ở các trạm có giá rẻ nhất và luôn đi xa nhất có thể.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<long long> c(n + 1, 0);
    long long re = LLONG_MAX;

    for (int i = 1; i < n; i++) {
        cin >> c[i];
        re = min(re, c[i]);
    }

    long long dapAn = LLONG_MAX;

    for (int soAo = 1; soAo * (soAo - 1) <= n + 2; soAo++) {
        long long tong = 0;
        int i = 0, ao = 1;

        while (i + ao < n) {
            i += ao;
            tong++;

            if (ao < soAo && c[i] <= 2 * re) {
                tong += c[i];
                ao++;
            }
        }

        dapAn = min(dapAn, tong);
    }

    cout << dapAn << endl;

    return 0;
}
