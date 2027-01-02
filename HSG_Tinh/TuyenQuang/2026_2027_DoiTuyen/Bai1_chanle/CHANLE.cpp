// Chẵn - lẻ - tổng tiền tố và đếm cặp, O(n)
//
// Thay số chẵn bằng +1 và số lẻ bằng -1. Hiệu giữa số lượng số chẵn và số lẻ của một đoạn là hiệu của hai tổng tiền tố, nên với mỗi
// vị trí cần đếm số tổng tiền tố trước đó nhỏ hơn đúng k.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<int> soLan(2 * n + 1, 0);
    int s = n;   // dời đi n để không âm
    soLan[s] = 1;

    long long ketQua = 0;
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;

        s += a % 2 == 0 ? 1 : -1;
        if (s - k >= 0) ketQua += soLan[s - k];
        soLan[s]++;
    }

    cout << ketQua << '\n';

    return 0;
}
