// Sai: nhân x với y bằng số 64 bit nên bị tràn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    unsigned long long n, x, y;
    cin >> n >> x >> y;

    unsigned long long b = x * y / __gcd(x, y);

    cout << (b == 0 ? 0 : n / b) << endl;

    return 0;
}
