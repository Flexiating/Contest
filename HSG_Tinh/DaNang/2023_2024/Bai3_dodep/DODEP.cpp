// Độ đẹp - giữ vị trí bắt đầu, O(n + q)
//
// Không cần dời các viên bi thật. Chỉ nhớ dau là vị trí thật của viên đang đứng đầu hàng.
// Xoay phải k vị trí thì viên đứng đầu mới là viên cách dau k vị trí về bên trái.
//
// Tổng chỉ đổi khi thay một viên, nên cập nhật tổng theo phần chênh lệch.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<long long> a(n);
    long long tong = 0;

    for (long long &x : a) {
        cin >> x;
        tong += x;
    }

    int dau = 0;

    while (q--) {
        int loai;
        cin >> loai;

        if (loai == 1) {
            int i;
            long long x;
            cin >> i >> x;

            int thuc = (dau + i - 1) % n;
            tong += x - a[thuc];
            a[thuc] = x;

            cout << tong << '\n';
        } else {
            int k;
            cin >> k;
            dau = (dau - k % n + n) % n;
        }
    }

    return 0;
}
