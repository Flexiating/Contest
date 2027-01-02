// SAI: lấy hiệu a/b - c/d mà quên giá trị tuyệt đối.

#include <bits/stdc++.h>
using namespace std;

void in(long long x, long long y) {
    long long u = __gcd(llabs(x), y);
    cout << x / u << ' ' << y / u << '\n';
}

int main() {
    long long a, b, c, d;
    cin >> a >> b >> c >> d;

    in(a * d + c * b, b * d);
    in(a * d - c * b, b * d);

    return 0;
}
