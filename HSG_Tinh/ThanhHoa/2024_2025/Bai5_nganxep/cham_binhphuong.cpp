// Chậm: quy hoạch động dãy con tăng dài nhất, O(N^2)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;

        vector<int> a(n), b(n), c(n + 1), f(n + 1, 1);
        for (int &x : a) cin >> x;
        for (int &x : b) cin >> x;
        for (int i = 0; i < n; i++) c[a[i]] = b[i];

        int dapAn = 0;

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j < i; j++) {
                if (c[j] < c[i] && f[j] + 1 > f[i]) f[i] = f[j] + 1;
            }

            dapAn = max(dapAn, f[i]);
        }

        cout << dapAn << '\n';
    }

    return 0;
}
