// Sai: quên điều kiện p khác q.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        string a, b;
        cin >> a >> b;

        long long m = b.size(), c0 = count(a.begin(), a.end(), '0'), c1 = a.size() - c0;
        int dapAn = 0;

        for (long long x = 1; x * c0 < m; x++) {
            long long y = m - x * c0;
            if (y % c1) continue;
            y /= c1;

            long long p = -1, q = -1, vt = 0;
            bool ok = true;

            for (char c : a) {
                long long &dau = c == '0' ? p : q;
                long long dai = c == '0' ? x : y;

                if (dau < 0) dau = vt;
                else if (b.compare(dau, dai, b, vt, dai) != 0) { ok = false; break; }

                vt += dai;
            }

            dapAn += ok;
        }

        cout << dapAn << '\n';
    }

    return 0;
}
