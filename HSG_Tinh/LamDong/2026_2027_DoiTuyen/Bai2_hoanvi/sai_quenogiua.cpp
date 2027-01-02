// Sai: chỉ tính lại hai vị trí a và b, quên các vị trí ở giữa.

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;

int main() {
    int k, n;
    cin >> k >> n;

    vector<int> p(k + 1);
    vector<long long> gt(k + 1, 1);
    for (int i = 1; i <= k; i++) cin >> p[i];
    for (int i = 1; i <= k; i++) gt[i] = gt[i - 1] * i % MOD;

    auto dem = [&](int i) {
        long long d = 0;
        for (int j = i + 1; j <= k; j++) d += p[j] < p[i];
        return d * gt[k - i] % MOD;
    };

    long long goc = 1;
    for (int i = 1; i <= k; i++) goc = (goc + dem(i)) % MOD;

    while (n--) {
        int a, b;
        cin >> a >> b;

        long long x = goc - dem(a) - dem(b);
        swap(p[a], p[b]);
        x += dem(a) + dem(b);
        swap(p[a], p[b]);

        cout << (x % MOD + MOD) % MOD << '\n';
    }

    return 0;
}
