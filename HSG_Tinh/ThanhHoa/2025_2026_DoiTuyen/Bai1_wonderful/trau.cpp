// Trâu: duyệt theo chiều rộng trên mọi hoán vị, bắt đầu từ các hoán vị tuyệt vời.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<int> p(n);
    iota(p.begin(), p.end(), 1);

    map<vector<int>, int> buoc;
    queue<vector<int>> hangDoi;

    do {
        bool ok = true;
        for (int i = 0; i < n; i++) ok &= p[i] != i + 1;

        if (ok) {
            buoc[p] = 0;
            hangDoi.push(p);
        }
    } while (next_permutation(p.begin(), p.end()));

    long long tong = 0;

    while (!hangDoi.empty()) {
        vector<int> x = hangDoi.front();
        hangDoi.pop();

        int d = buoc[x];
        tong += (long long)d * d;

        for (int i = 0; i + 1 < n; i++) {
            swap(x[i], x[i + 1]);

            if (!buoc.count(x)) {
                buoc[x] = d + 1;
                hangDoi.push(x);
            }

            swap(x[i], x[i + 1]);
        }
    }

    cout << tong % 998244353 << endl;

    return 0;
}
