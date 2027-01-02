// Lời giải trâu: đảo đèn đúng như đề bài.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    cin >> n >> q;

    vector<bool> bat(n + 1, false);

    for (int i = 1; i <= n; i++)
        for (int j = i; j <= n; j += i) bat[j] = !bat[j];

    while (q--) {
        int l, r, dem = 0, lon = 0;
        cin >> l >> r;

        for (int i = l; i <= r; i++) {
            if (bat[i]) {
                dem++;
                lon = i;
            }
        }

        cout << dem << ' ' << lon << '\n';
    }

    return 0;
}
