// Chia cụm dự án - O(N^2)
//
// Gọi S[i] là tổng i số đầu, f[i] là lợi nhuận lớn nhất khi chia i dự án đầu:
//     f[i] = max(f[j] + (S[i] - S[j])^2 - c), với i - k <= j < i.
// N không quá 10^4 nên duyệt trực tiếp 5 * 10^7 cặp là đủ nhanh.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    long long c;
    cin >> n >> c >> k;

    vector<long long> tong(n + 1, 0), loiNhuan(n + 1, LLONG_MIN);

    for (int i = 1; i <= n; i++) {
        cin >> tong[i];
        tong[i] += tong[i - 1];
    }

    loiNhuan[0] = 0;

    for (int i = 1; i <= n; i++) {
        for (int j = max(0, i - k); j < i; j++) {
            long long doan = tong[i] - tong[j];

            loiNhuan[i] = max(loiNhuan[i], loiNhuan[j] + doan * doan - c);
        }
    }

    cout << loiNhuan[n] << '\n';

    return 0;
}
