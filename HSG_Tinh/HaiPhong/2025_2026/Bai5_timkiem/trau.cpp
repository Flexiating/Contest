// Lời giải trâu: đếm ước bằng cách thử tới căn bậc hai, rồi tìm lần lượt sang phải.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n), f(n, 0);

    for (int i = 0; i < n; i++) {
        cin >> a[i];

        for (int d = 1; 1LL * d * d <= a[i]; d++)
            if (a[i] % d == 0) f[i] += 1LL * d * d == a[i] ? 1 : 2;
    }

    for (int i = 0; i < n; i++) {
        int j = i + 1;
        while (j < n && f[j] <= f[i]) j++;

        cout << (j < n ? a[j] : -1) << " \n"[i == n - 1];
    }

    return 0;
}
