// Chia bút - đếm theo bội, O(n + A log A)
//
// Với mỗi d, tổng số bút thừa là S - d * (tổng các a_i / d), trong đó S là tổng mọi a_i. Tổng các thương a_i / d bằng tổng
// theo k = 1, 2, 3, ... của số hộp có a_i >= k * d. Dùng mảng đếm cộng dồn thì mỗi d tốn A / d bước, tất cả là O(A log A).

#include <bits/stdc++.h>
using namespace std;

const int MAX_A = 1000000;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, l, r;
    cin >> n >> l >> r;

    vector<int> soHop(MAX_A + 2, 0);   // soHop[x]: số hộp có ít nhất x bút
    long long tong = 0;

    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        soHop[a]++;
        tong += a;
    }
    for (int x = MAX_A; x >= 1; x--) soHop[x] += soHop[x + 1];

    long long itNhat = LLONG_MAX;
    int chon = 0;

    for (int d = l; d <= r; d++) {
        long long soGoi = 0;
        for (int boi = d; boi <= MAX_A; boi += d) soGoi += soHop[boi];

        long long thua = tong - soGoi * d;
        if (thua < itNhat) {
            itNhat = thua;
            chon = d;
        }
    }

    cout << itNhat << ' ' << chon << '\n';

    return 0;
}
