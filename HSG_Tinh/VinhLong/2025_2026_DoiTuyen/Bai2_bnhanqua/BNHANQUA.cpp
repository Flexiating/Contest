// Nhận quà - tổng cộng dồn theo modulo M, O(N * (độ dài số + log X))
//
// Gọi S_i là tổng a_1^X + ... + a_i^X lấy dư cho M. Đoạn (i, j] có tổng chia hết
// cho M khi và chỉ khi S_i = S_j. Vậy đếm số cặp vị trí có S bằng nhau.
//
// Số a_i có thể vượt quá 64 bit nên đọc dưới dạng xâu và lấy dư từng chữ số.

#include <bits/stdc++.h>
using namespace std;

long long docLayDu(const string &so, long long m) {
    long long du = 0;

    for (char c : so) du = (du * 10 + (c - '0')) % m;
    return du;
}

long long luyThua(long long coSo, long long mu, long long m) {
    long long ketQua = 1 % m;

    while (mu > 0) {
        if (mu % 2 == 1) ketQua = ketQua * coSo % m;
        coSo = coSo * coSo % m;
        mu /= 2;
    }

    return ketQua;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    long long x;
    cin >> n >> x >> m;

    vector<int> dem(m, 0);
    dem[0] = 1;    // S_0 = 0

    long long s = 0, ketQua = 0;

    for (int i = 0; i < n; i++) {
        string so;
        cin >> so;

        s = (s + luyThua(docLayDu(so, m), x, m)) % m;

        ketQua += dem[s];
        dem[s]++;
    }

    cout << ketQua << endl;

    return 0;
}
