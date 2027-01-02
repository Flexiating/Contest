// Trâu: tính lại tổng của từng cửa sổ, O(N * M).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<long long> a(n);
    for (long long &x : a) cin >> x;

    long long ketQua = LLONG_MIN;
    for (int i = 0; i + m <= n; i++) {
        long long tong = 0;
        for (int j = i; j < i + m; j++) tong += a[j];
        ketQua = max(ketQua, tong);
    }

    cout << ketQua << '\n';
    return 0;
}
