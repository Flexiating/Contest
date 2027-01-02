// Đếm bội - bù trừ, O(log)
//
// Trong các số từ 1 tới x có x / a bội của a, x / b bội của b và x / L bội của cả hai, với L = BCNN(a, b).
// Số chia hết cho đúng một trong hai: bỏ các bội chung ra khỏi cả hai phần, tức là x / a + x / b - 2 * (x / L).

#include <bits/stdc++.h>
using namespace std;

long long l, r, a, b, boiChung;

long long dem(long long x) {
    return x / a + x / b - 2 * (x / boiChung);
}

int main() {
    cin >> l >> r >> a >> b;

    boiChung = a / __gcd(a, b) * b;

    cout << dem(r) - dem(l - 1) << '\n';

    return 0;
}
