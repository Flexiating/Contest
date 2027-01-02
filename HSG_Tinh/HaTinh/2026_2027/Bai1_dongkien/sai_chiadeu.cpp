// Sai: đóng kiện ngay khi khối lượng đạt mức trung bình.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k, l;
    cin >> n >> k >> l;

    vector<long long> a(n);
    for (auto &x : a) cin >> x;

    long long muc = (accumulate(a.begin(), a.end(), 0LL) + k - 1) / k, tong = 0, ketQua = 0;
    int mon = 0;
    for (auto x : a) {
        if (mon == l || tong >= muc) tong = mon = 0;
        tong += x, mon++;
        ketQua = max(ketQua, tong);
    }

    cout << ketQua << '\n';
    return 0;
}
