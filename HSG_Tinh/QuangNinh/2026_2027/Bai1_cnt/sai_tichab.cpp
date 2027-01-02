// Sai: dùng a * b thay cho bội chung nhỏ nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long l, r, a, b;
    cin >> l >> r >> a >> b;

    long long c = a * b;
    auto dem = [&](long long x) { return x / a + x / b - 2 * (x / c); };

    cout << dem(r) - dem(l - 1) << '\n';
    return 0;
}
