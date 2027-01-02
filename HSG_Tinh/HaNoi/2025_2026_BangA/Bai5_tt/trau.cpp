// Thông tin - lời giải trâu O(N^2): thử mọi đoạn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    long long s;
    cin >> n >> k >> s;

    vector<long long> a(n), w(n);

    for (auto &x : a) cin >> x;
    for (auto &x : w) cin >> x;

    bool coDoan = false;
    long long dapAn = 0;

    for (int i = 0; i < n; i++) {
        long long tongA = 0, tongW = 0;

        for (int j = i; j < n; j++) {
            tongA += a[j];
            tongW += w[j];

            if ((j - i + 1) % k == 0 && tongW <= s) {
                if (!coDoan || tongA > dapAn) dapAn = tongA;
                coDoan = true;
            }
        }
    }

    cout << dapAn << '\n';

    return 0;
}
