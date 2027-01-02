// Số nguyên tố - O(M log log M): sàng nguyên tố rồi cộng các chữ số.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    vector<bool> nguyenTo(m + 1, true);
    nguyenTo[0] = nguyenTo[1] = false;

    for (int i = 2; i * i <= m; i++) {
        if (!nguyenTo[i]) continue;

        for (int j = i * i; j <= m; j += i) nguyenTo[j] = false;
    }

    int tong = 0;

    for (int i = n; i <= m; i++) {
        if (!nguyenTo[i]) continue;

        for (int x = i; x > 0; x /= 10) tong += x % 10;
    }

    cout << tong << '\n';

    return 0;
}
