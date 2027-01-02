// Tổng - công thức, O(1)
//
// Tổng các số nguyên dương nhỏ hơn N là 1 + 2 + ... + (N - 1) = N * (N - 1) / 2.
// Với N = 10^9 kết quả khoảng 5 * 10^17 nên phải dùng long long.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    cin >> n;

    cout << n * (n - 1) / 2 << endl;

    return 0;
}
