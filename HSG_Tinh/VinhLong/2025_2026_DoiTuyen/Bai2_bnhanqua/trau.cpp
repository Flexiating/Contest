// Lời giải trâu: nhân X lần để tính luỹ thừa, rồi xét mọi đoạn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, x, m;
    cin >> n >> x >> m;

    vector<long long> a(n);

    for (long long &v : a) {
        string so;
        cin >> so;

        long long coSo = 0;
        for (char c : so) coSo = (coSo * 10 + c - '0') % m;

        v = 1 % m;
        for (long long i = 0; i < x; i++) v = v * coSo % m;
    }

    long long ketQua = 0;

    for (int l = 0; l < n; l++) {
        long long tong = 0;

        for (int r = l; r < n; r++) {
            tong += a[r];
            if (tong % m == 0) ketQua++;
        }
    }

    cout << ketQua << endl;

    return 0;
}
