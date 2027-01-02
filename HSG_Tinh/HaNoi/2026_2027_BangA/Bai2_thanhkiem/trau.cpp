// Thanh kiếm - lời giải trâu O(N^2): so từng cặp thanh kiếm.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<int> a(n), b(n);

    for (int i = 0; i < n; i++) {
        cin >> a[i] >> b[i];
    }

    int dem = 0;

    for (int i = 0; i < n; i++) {
        bool huuIch = true;

        for (int j = 0; j < n; j++) {
            if (j != i && a[j] >= a[i] && b[j] >= b[i]) {
                huuIch = false;
            }
        }

        dem += huuIch;
    }

    cout << dem << '\n';

    return 0;
}
