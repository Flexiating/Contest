// Lời giải trâu: mỗi ngày chọn k người còn nhiều ngày nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;

    while (t--) {
        int n, k, ngay = 0;
        cin >> n >> k;

        vector<int> a(n);
        for (int &x : a) cin >> x;

        while (true) {
            sort(a.rbegin(), a.rend());
            if (a[k - 1] == 0) break;

            for (int i = 0; i < k; i++) a[i]--;
            ngay++;
        }

        cout << ngay << '\n';
    }

    return 0;
}
