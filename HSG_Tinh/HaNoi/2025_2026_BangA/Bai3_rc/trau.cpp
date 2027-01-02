// Rừng cây - lời giải trâu O(N^2): cộng từng cặp khác loại.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    vector<long long> b(n), c(n);

    for (auto &x : b) cin >> x;
    for (auto &x : c) cin >> x;

    long long tong = 0;

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (b[i] != b[j]) tong += llabs(c[i] - c[j]);
        }
    }

    cout << tong << '\n';

    return 0;
}
