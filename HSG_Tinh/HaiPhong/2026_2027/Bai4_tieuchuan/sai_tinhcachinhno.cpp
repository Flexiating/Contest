// Sai: cộng cả chính số đó vào tổng ước.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long m;
    cin >> n >> m;

    vector<long long> f(n, 0);

    for (long long &tong : f) {
        int x;
        cin >> x;

        for (int d = 1; 1LL * d * d <= x; d++) {
            if (x % d != 0) continue;

            tong += d;
            if (d != x / d) tong += x / d;
        }
    }

    multiset<long long> cuaSo;
    int trai = 0, dapAn = 0;

    for (int phai = 0; phai < n; phai++) {
        cuaSo.insert(f[phai]);

        while (*cuaSo.rbegin() - *cuaSo.begin() > m) cuaSo.erase(cuaSo.find(f[trai++]));

        dapAn = max(dapAn, phai - trai + 1);
    }

    cout << dapAn << endl;

    return 0;
}
