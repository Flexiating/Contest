// SAI: nhân hai số tới 10^9 trong kiểu int.

#include <bits/stdc++.h>
using namespace std;

void in(int x, int y) {
    int u = __gcd(x, y);
    if (u == 0) u = 1;
    cout << x / u << ' ' << y / u << '\n';
}

int main() {
    unsigned a, b, c, d;
    cin >> a >> b >> c >> d;

    in(a * d + c * b, b * d);
    in(abs((int)(a * d - c * b)), b * d);

    return 0;
}
