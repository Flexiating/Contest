// Sai: bớt cả K vào một đoạn có tổng lớn nhất, quên các đoạn khác.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long k;
    cin >> n >> k;

    long long tong = 0, lonNhat = LLONG_MIN;

    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        tong = max(tong, 0LL) + x;
        lonNhat = max(lonNhat, tong);
    }

    cout << lonNhat - k << endl;

    return 0;
}
