// Sai: lấy tổng chia k, quên rằng một người không thể làm hai phần trong cùng một ngày.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        long long n, k, tong = 0, x;
        cin >> n >> k;

        for (int i = 0; i < n; i++) {
            cin >> x;
            tong += x;
        }

        cout << tong / k << '\n';
    }

    return 0;
}
