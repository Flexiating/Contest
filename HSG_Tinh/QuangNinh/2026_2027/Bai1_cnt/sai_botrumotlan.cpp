// Sai: chỉ trừ bội chung một lần, tức là vẫn đếm các số chia hết cho cả hai.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long l, r, a, b;
    cin >> l >> r >> a >> b;

    long long c = a / __gcd(a, b) * b;
    auto dem = [&](long long x) { return x / a + x / b - x / c; };

    cout << dem(r) - dem(l - 1) << '\n';
    return 0;
}
