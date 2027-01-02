// Sai: luỹ thừa nhanh nhưng không lấy mô đun 10 nên bị tràn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    unsigned long long a, n, r = 1;
    cin >> a >> n;

    while (n > 0) {
        if (n & 1) r *= a;
        a *= a;
        n >>= 1;
    }

    cout << r % 10 << endl;

    return 0;
}
