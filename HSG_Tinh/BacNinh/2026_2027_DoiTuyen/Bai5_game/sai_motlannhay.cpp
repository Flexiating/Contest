// Sai: chỉ nhảy tới một ô phát sáng rồi đi bộ tới góc.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, k, x, y;
    cin >> n >> k >> x >> y;

    auto goc = [&](long long r, long long c) { return min(r - 1, n - r) + min(c - 1, n - c); };
    long long kq = goc(x, y);
    while (k--) {
        long long r, c;
        cin >> r >> c;
        kq = min(kq, min(llabs(x - r), llabs(y - c)) + goc(r, c));
    }
    cout << kq << '\n';
    return 0;
}
