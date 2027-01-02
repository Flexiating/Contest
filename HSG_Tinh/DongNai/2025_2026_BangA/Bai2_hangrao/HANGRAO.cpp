// Hàng rào - O(sqrt(N))
//
// Viết N = s * t^2 với s không chia hết cho số chính phương nào lớn hơn 1.
// N * M là số chính phương khi và chỉ khi M = s * x^2. Số giá trị x nguyên
// dương có s * x^2 <= K là phần nguyên của sqrt(K / s).

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long k, n;
    cin >> k >> n;

    long long s = 1;

    for (long long p = 2; p * p <= n; p++) {
        int soMu = 0;

        while (n % p == 0) {
            n /= p;
            soMu++;
        }

        if (soMu % 2 == 1) s *= p;
    }

    s *= n;   // thừa số nguyên tố lớn còn lại, hoặc 1

    long long gioiHan = k / s;
    long long x = sqrtl((long double) gioiHan);

    // Chỉnh lại sai số của sqrtl.
    while (x * x > gioiHan) x--;
    while ((x + 1) * (x + 1) <= gioiHan) x++;

    cout << x << '\n';

    return 0;
}
