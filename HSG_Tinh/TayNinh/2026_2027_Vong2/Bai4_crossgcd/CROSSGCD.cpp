// Kết nối khác nhóm - O(A log A)
//
// Gọi c1[d], c2[d] là số thiết bị của khu 1, khu 2 có mã chia hết cho d. Theo
// công thức Möbius, số cặp khác khu có ước chung lớn nhất bằng 1 là
//     tổng mu(d) * c1[d] * c2[d].

#include <bits/stdc++.h>
using namespace std;

const int MAX = 1'000'000;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> dem1(MAX + 1, 0), dem2(MAX + 1, 0);

    while (n--) {
        int a, g;
        cin >> a >> g;

        if (g == 1) dem1[a]++;
        else        dem2[a]++;
    }

    // mu[1] = 1, và tổng mu(d) trên các ước d của mọi số lớn hơn 1 bằng 0.
    vector<int> mu(MAX + 1, 0);
    mu[1] = 1;

    for (int d = 1; d <= MAX; d++) {
        if (mu[d] == 0) continue;

        for (int j = 2 * d; j <= MAX; j += d) mu[j] -= mu[d];
    }

    long long dapAn = 0;

    for (int d = 1; d <= MAX; d++) {
        if (mu[d] == 0) continue;

        long long c1 = 0, c2 = 0;

        for (int j = d; j <= MAX; j += d) {
            c1 += dem1[j];
            c2 += dem2[j];
        }

        dapAn += mu[d] * c1 * c2;
    }

    cout << dapAn << '\n';

    return 0;
}
