// Sai: chỉ kiểm tra con gà nằm trong hình chữ nhật bao quanh các con chó.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k, dem = 0;
    long long a = LLONG_MAX, b = LLONG_MIN, c = a, d = b, x, y;
    cin >> n;
    while (n--) cin >> x >> y, a = min(a, x), b = max(b, x), c = min(c, y), d = max(d, y);
    cin >> k;
    while (k--) cin >> x >> y, dem += a <= x && x <= b && c <= y && y <= d;
    cout << dem << '\n';
    return 0;
}
