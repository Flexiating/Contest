// Sai: ở mỗi thành phố chọn ngay cách cho điểm cao hơn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, c, a, tr, s = 0;
    cin >> n >> c >> tr;
    for (int i = 2; i <= n; i++) {
        cin >> a;
        long long x = (a - tr) * (a - tr), y = (a - c) * (a - c);
        if (i == n || x >= y) s += x, tr = a;
        else s += y;
    }
    cout << s << '\n';
    return 0;
}
