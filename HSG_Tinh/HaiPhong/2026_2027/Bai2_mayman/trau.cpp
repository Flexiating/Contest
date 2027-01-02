// Lời giải trâu: với mỗi truy vấn, đếm ước của từng số.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    while (q--) {
        int a, b, dem = 0;
        cin >> a >> b;

        for (int x = a; x <= b; x++) {
            int uoc = 0;

            for (int d = 1; d * d <= x; d++)
                if (x % d == 0) uoc += d * d == x ? 1 : 2;

            dem += uoc == 4;
        }

        cout << dem << '\n';
    }

    return 0;
}
