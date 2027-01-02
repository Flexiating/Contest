// Đèn lồng - O(N)
//
// Cho mỗi đèn vàng giá trị +1, mỗi đèn đỏ giá trị -2. Đoạn đẹp là đoạn có
// tổng bằng 0, tức là hai tổng tiền tố ở hai đầu bằng nhau. Lưu vị trí đầu
// tiên của mỗi tổng tiền tố để có đoạn dài nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    int n = s.size();

    // Tổng tiền tố nằm trong [-2n, n], cộng thêm 2n để làm chỉ số.
    vector<int> dauTien(3 * n + 1, -1);

    int tong = 2 * n;
    int dapAn = 0;

    dauTien[tong] = 0;

    for (int i = 1; i <= n; i++) {
        tong += (s[i - 1] == 'V' ? 1 : -2);

        if (dauTien[tong] == -1) {
            dauTien[tong] = i;
        } else {
            dapAn = max(dapAn, i - dauTien[tong]);
        }
    }

    cout << dapAn << '\n';

    return 0;
}
