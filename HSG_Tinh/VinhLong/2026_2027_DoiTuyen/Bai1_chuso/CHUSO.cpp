// Giải mã tín hiệu - O(log N)
//
// Gọi L(n) là chữ số khác 0 cuối cùng của n!. Chia các số 1..n thành các khối 5 số:
//   - các bội của 5 đóng góp 5^(n/5) * (n/5)!;
//   - mỗi khối gồm 4 số còn lại có tích tận cùng bằng 4 (1*2*3*4 = 24, 6*7*8*9 = 3024).
// Ghép mỗi thừa số 5 với một thừa số 2 rồi bỏ đi. Khối 4 số sau khi bỏ một thừa số
// 2 thì tận cùng là 2, nên với n >= 2:
//     L(n) = L(n / 5) * 2^(n / 5) * (phần lẻ)!  (mod 10).

#include <bits/stdc++.h>
using namespace std;

int chuSoCuoi(long long n) {
    const int GIAI_THUA[5] = {1, 1, 2, 6, 4};        // k! mod 10 với k < 5
    const int LUY_THUA_2[4] = {6, 2, 4, 8};          // 2^m mod 10 theo m mod 4, m > 0

    if (n < 5) return GIAI_THUA[n];

    long long khoi = n / 5;

    return chuSoCuoi(khoi) * LUY_THUA_2[khoi % 4] * GIAI_THUA[n % 5] % 10;
}

int main() {
    long long n;
    cin >> n;

    cout << chuSoCuoi(n) << '\n';

    return 0;
}
