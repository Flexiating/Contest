// Tổng lợi nhuận lớn nhất - cửa sổ trượt, O(N)
//
// Giữ tổng của M số gần nhất: mỗi bước cộng số mới vào và trừ số vừa ra khỏi cửa sổ.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<long long> a(n);
    for (long long &x : a) cin >> x;

    long long tong = 0, ketQua = LLONG_MIN;

    for (int i = 0; i < n; i++) {
        tong += a[i];
        if (i >= m) tong -= a[i - m];
        if (i >= m - 1) ketQua = max(ketQua, tong);
    }

    cout << ketQua << '\n';

    return 0;
}
