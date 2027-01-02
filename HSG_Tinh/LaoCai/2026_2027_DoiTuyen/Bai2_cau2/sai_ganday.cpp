// Sai: chỉ thử 100 thành phố gần nhất làm nơi nghỉ đêm trước đó.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, c;
    cin >> n >> c;
    vector<long long> a(n), f(n, LLONG_MIN);
    for (auto &x : a) cin >> x;
    f[0] = 0;
    for (int i = 1; i < n; i++) {
        long long qua = 0;
        for (int j = i - 1; j >= max(0, i - 100); j--) {
            f[i] = max(f[i], f[j] + (a[i] - a[j]) * (a[i] - a[j]) + qua);
            qua += (a[j] - c) * (a[j] - c);
        }
    }
    cout << f[n - 1] << '\n';
    return 0;
}
