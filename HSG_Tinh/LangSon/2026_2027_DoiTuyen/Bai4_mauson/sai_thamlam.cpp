// Sai: chọn tham lam từ trái sang phải, gặp trạm đủ cao là lấy.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, d, cuoi = -4e18, dem = 0;
    cin >> n >> d;
    while (n--) {
        long long x;
        cin >> x;
        if (x >= cuoi + d) cuoi = x, dem++;
    }
    cout << dem << '\n';
    return 0;
}
