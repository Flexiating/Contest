// Sai: cho rằng Nam luôn đi qua mọi trò chơi.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, t, a, b;
    cin >> n >> t >> a >> b;

    n = min(n, t / b);
    vector<long long> k(n);
    for (auto &x : k) cin >> x;

    sort(k.rbegin(), k.rend());

    long long soTro = min(n, (t - n * b) / (a - b)), tong = 0;
    for (int i = 0; i < soTro; i++) tong += k[i];

    cout << tong << endl;

    return 0;
}
