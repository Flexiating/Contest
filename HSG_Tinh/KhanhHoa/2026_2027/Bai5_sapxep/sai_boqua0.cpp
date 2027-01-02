// Sai: quên sản phẩm số 0.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int soCau;
    cin >> soCau;

    while (soCau--) {
        long long n, k, x, d;
        cin >> n >> k >> x >> d;

        long long q = n / k, r = n % k;
        long long truoc = x ? q + (x - 1) * q + min(x - 1, r) : 0;
        long long viTri = (truoc + d - 1) % n;

        for (int lan = 0; lan < 1; lan++) {
            if (viTri < q) {
                cout << (q - viTri) * k << '\n';
                break;
            }

            viTri -= q;

            if (viTri < r * (q + 1))
                cout << 1 + viTri / (q + 1) + (q - viTri % (q + 1)) * k << '\n';
            else {
                viTri -= r * (q + 1);
                cout << r + 1 + viTri / q + (q - 1 - viTri % q) * k << '\n';
            }
        }
    }

    return 0;
}
