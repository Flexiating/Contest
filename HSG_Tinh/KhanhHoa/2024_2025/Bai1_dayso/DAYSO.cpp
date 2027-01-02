// Dãy số - hiệu hai tổng tiền tố, O(N)
//
// Tổng i số đầu của A bằng i * b_i, nên a_i = i * b_i - (i - 1) * b_(i-1).
// Các tích lên tới 10^11 nên phải dùng số 64 bit.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    long long tongTruoc = 0;

    for (int i = 1; i <= n; i++) {
        long long b;
        cin >> b;

        long long tong = b * i;
        cout << tong - tongTruoc << ' ';
        tongTruoc = tong;
    }

    cout << endl;

    return 0;
}
