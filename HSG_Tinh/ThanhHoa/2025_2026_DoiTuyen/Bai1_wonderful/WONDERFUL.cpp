// Hoán vị tuyệt vời - đếm theo đoạn cố định, O(n)
//
// Gọi i là điểm cố định nếu p_i = i. Trong một dãy liền L điểm cố định, mỗi lần đổi chỗ phá được
// nhiều nhất hai điểm, nên cần ceil(L / 2) thao tác. f(p) là tổng của ceil(L / 2) theo các dãy.
//
// Viết ceil(L / 2) bằng số vị trí có thứ tự lẻ trong dãy. Vị trí i có thứ tự lẻ khi và chỉ khi
//   1[i cố định] - 1[i-1, i cố định] + 1[i-2, i-1, i cố định] - ... = 1.
// Vậy f(p) là tổng theo mọi đoạn I của (-1)^(|I| - 1) * 1[mọi điểm của I cố định].
//
// Bình phương lên được tổng theo các cặp đoạn (I, J) của (-1)^(|I| + |J|) * 1[I và J đều cố định].
// Nếu hợp của I và J có u điểm thì có (n - u)! hoán vị thoả mãn. Với mỗi u:
//   - I, J rời nhau: 2 (u - 1) C(n - u + 2, 2) cặp, dấu (-1)^u;
//   - I, J giao nhau: hợp là một trong n - u + 1 đoạn dài u. Nếu giao có u - d điểm thì có 4d cặp
//     (d >= 1) với dấu (-1)^d, còn d = 0 thì có 1 cặp.

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

int main() {
    long long n;
    cin >> n;

    vector<long long> giaiThua(n + 1);
    giaiThua[0] = 1;
    for (int i = 1; i <= n; i++) giaiThua[i] = giaiThua[i - 1] * i % MOD;

    long long dapAn = 0;
    long long giaoNhau = 1;    // 1 + tổng của 4d (-1)^d với d từ 1 tới u - 1

    for (long long u = 1; u <= n; u++) {
        if (u > 1) {
            long long d = u - 1;
            giaoNhau += d % 2 == 0 ? 4 * d : -4 * d;
            giaoNhau = (giaoNhau % MOD + MOD) % MOD;
        }

        long long chonHai = (n - u + 2) * (n - u + 1) / 2 % MOD;
        long long roiNhau = 2 * (u - 1) % MOD * chonHai % MOD;
        if (u % 2 == 1) roiNhau = (MOD - roiNhau) % MOD;

        long long tong = ((n - u + 1) * giaoNhau + roiNhau) % MOD;
        dapAn = (dapAn + giaiThua[n - u] * tong) % MOD;
    }

    cout << dapAn << endl;

    return 0;
}
