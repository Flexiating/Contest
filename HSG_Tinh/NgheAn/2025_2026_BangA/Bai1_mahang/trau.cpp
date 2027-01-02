// Lời giải trâu: duyệt từng mã và đếm sản phẩm tốt.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long a, b, n, x = 0;
    cin >> a >> b >> n;

    while (n > 0) {
        x++;
        if (x % a != 0 && x % b != 0) n--;
    }

    cout << x << endl;

    return 0;
}
