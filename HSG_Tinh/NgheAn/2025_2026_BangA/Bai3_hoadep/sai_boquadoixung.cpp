// Sai: chỉ đếm trường hợp hai màu cùng ở nửa trái.

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;

long long luyThua(long long x, long long mu) {
    long long kq = 1;

    for (; mu > 0; mu /= 2) {
        if (mu % 2 == 1) kq = kq * x % MOD;
        x = x * x % MOD;
    }

    return kq;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    int n = s.size(), nua = n / 2;
    map<char, int> dem;
    for (char c : s) dem[c]++;

    long long cachXep = 1;
    for (int i = 1; i <= nua; i++) cachXep = cachXep * i % MOD * i % MOD;

    for (auto [c, k] : dem)
        for (int i = 1; i <= k; i++) cachXep = cachXep * luyThua(i, MOD - 2) % MOD;

    map<pair<char, char>, long long> nho;
    int q;
    cin >> q;

    while (q--) {
        int x, y;
        cin >> x >> y;

        pair<char, char> khoa = {s[x - 1], s[y - 1]};

        if (!nho.count(khoa)) {
            vector<long long> f(nua + 1, 0);
            f[0] = 1;
            int can = nua;

            for (auto [c, k] : dem) {
                if (c == khoa.first || c == khoa.second) {
                    can -= k;
                    continue;
                }

                for (int t = nua; t >= k; t--) f[t] = (f[t] + f[t - k]) % MOD;
            }

            nho[khoa] = can < 0 ? 0 : f[can] * cachXep % MOD;
        }

        cout << nho[khoa] << '\n';
    }

    return 0;
}
