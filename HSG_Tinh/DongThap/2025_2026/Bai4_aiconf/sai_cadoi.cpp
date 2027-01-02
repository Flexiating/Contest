// SAI: chọn cố định M người ngồi suốt, trong khi có thể đổi chỗ theo thời gian.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<__int128> c;
    __int128 t = 0;
    for (int i = 0; i < n; i++) {
        long long a, b, s, f;
        cin >> a >> b >> s >> f;
        t += (__int128) b * (f - s);
        c.push_back((__int128) (a - b) * (f - s));
    }
    sort(c.rbegin(), c.rend());
    for (int i = 0; i < min(n, m) && c[i] > 0; i++) t += c[i];
    cout << (long long) t << '\n';
}
