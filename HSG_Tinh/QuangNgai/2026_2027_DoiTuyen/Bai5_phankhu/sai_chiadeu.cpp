// Sai: chia dãy thành k khu dài gần bằng nhau.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, k, s = 0;
    cin >> n >> k;
    vector<int> c(n + 1);
    for (long long i = 0, khu = 0; i < n; i++) {
        int a;
        cin >> a;
        if (i * k / n != khu) khu = i * k / n, fill(c.begin(), c.end(), 0);
        s += c[a]++;
    }
    cout << s << '\n';
    return 0;
}
