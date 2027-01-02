// Dãy F-Fibonacci - O(N * 70)
//
// Gọi dp[i] là số cách chia i phần tử đầu, p[i] là tổng i phần tử đầu:
//     dp[i] = tổng dp[j] với p[i] - p[j] là một số của dãy F.
//
// Dãy F tăng nhanh nên chỉ có khoảng 70 số không vượt quá tổng cả dãy.
// Vì A[i] > 0 nên p tăng. Với mỗi số của dãy F, vị trí j cần tìm chỉ tiến
// về bên phải khi i tăng: mỗi số dùng một con trỏ riêng.

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<long long> p(n + 1, 0);

    for (int i = 1; i <= n; i++) {
        cin >> p[i];
        p[i] += p[i - 1];
    }

    long long x, y;
    cin >> x >> y;

    vector<long long> f;

    while (x <= p[n]) {
        // F0 và F1 có thể bằng nhau, chỉ tính một lần.
        if (f.empty() || f.back() != x) f.push_back(x);

        long long tiep = x + y;
        x = y;
        y = tiep;
    }

    vector<int> conTro(f.size(), 0);
    vector<long long> dp(n + 1, 0);

    dp[0] = 1;

    for (int i = 1; i <= n; i++) {
        for (size_t k = 0; k < f.size(); k++) {
            int &j = conTro[k];

            while (p[i] - p[j] > f[k]) j++;

            if (p[i] - p[j] == f[k]) dp[i] += dp[j];
        }

        dp[i] %= MOD;
    }

    cout << dp[n] << '\n';

    return 0;
}
