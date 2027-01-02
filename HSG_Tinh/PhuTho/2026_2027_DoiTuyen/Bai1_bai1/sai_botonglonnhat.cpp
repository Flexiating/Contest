// Sai: tìm tổng lớn nhất, nếu chẵn thì bớt đi số lẻ nhỏ nhất của cả dãy.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    long long b = 0, c = 0, le = 4e18;
    while (n--) {
        long long a, m;
        cin >> a;
        if (a % 2) le = min(le, a);
        m = max(b, c), c = b + a, b = m;
    }
    long long t = max(b, c);
    cout << (t % 2 ? t : le < 4e18 ? t - le : -1) << '\n';
    return 0;
}
