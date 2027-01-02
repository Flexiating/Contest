// Số đặc biệt - quy hoạch động chữ số
//
// dem(x) là số số đặc biệt trong [0, x]. Đi từ chữ số cao nhất: ở vị trí i,
// đặt một chữ số nhỏ hơn chữ số của x thì các chữ số sau tự do. Gọi
// cach[k][t] là số cách chọn k chữ số tự do có tổng t, cộng các cách làm tổng
// toàn bộ là số nguyên tố. Đáp án là dem(R) - dem(L - 1).

#include <bits/stdc++.h>
using namespace std;

const int SO_CHU_SO = 17, TONG = 9 * SO_CHU_SO;

long long cach[SO_CHU_SO + 1][TONG + 10];

bool nguyenTo(int x) {
    if (x < 2) return false;

    for (int i = 2; i * i <= x; i++) {
        if (x % i == 0) return false;
    }

    return true;
}

long long dem(long long x) {
    string s = to_string(x + 1);   // đếm các số nhỏ hơn hẳn x + 1
    int daDat = 0;
    long long ketQua = 0;

    for (size_t i = 0; i < s.size(); i++) {
        int conLai = s.size() - i - 1;

        for (int c = 0; c < s[i] - '0'; c++) {
            for (int t = 0; t <= 9 * conLai; t++) {
                if (nguyenTo(daDat + c + t)) ketQua += cach[conLai][t];
            }
        }

        daDat += s[i] - '0';
    }

    return ketQua;
}

int main() {
    cach[0][0] = 1;

    for (int k = 1; k <= SO_CHU_SO; k++) {
        for (int t = 0; t <= 9 * k; t++) {
            for (int c = 0; c <= min(9, t); c++) cach[k][t] += cach[k - 1][t - c];
        }
    }

    long long l, r;
    cin >> l >> r;

    cout << dem(r) - dem(l - 1) << '\n';

    return 0;
}
