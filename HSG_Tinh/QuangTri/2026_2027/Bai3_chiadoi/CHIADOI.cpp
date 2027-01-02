// Xâu chia đôi - mặt nạ chẵn lẻ của tiền tố, O(n log n)
//
// Một xâu là xâu chia đôi khi mỗi chữ cái xuất hiện một số chẵn lần. Gọi P_i là mặt nạ 26 bit, bit c bằng 1 nếu chữ cái c
// xuất hiện lẻ lần trong i kí tự đầu. Xâu con từ i + 1 tới j là xâu chia đôi khi và chỉ khi P_i = P_j.
//
// Sắp xếp các giá trị P rồi đếm số cặp bằng nhau.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    int n = s.size();
    vector<int> p(n + 1, 0);
    for (int i = 0; i < n; i++) p[i + 1] = p[i] ^ (1 << (s[i] - 'a'));

    sort(p.begin(), p.end());

    long long ketQua = 0, bangNhau = 0;
    for (int i = 1; i <= n; i++) {
        bangNhau = (p[i] == p[i - 1]) ? bangNhau + 1 : 0;
        ketQua += bangNhau;
    }

    cout << ketQua << '\n';

    return 0;
}
