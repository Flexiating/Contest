// Trò chơi xếp hình - mặt nạ bit, O(30 * n)
//
// Chọn 2k + 1 miếng liên tiếp. Ghép được k cặp cùng màu khi chỉ có đúng một màu xuất hiện
// lẻ lần; miếng thừa của màu đó làm mái.
//
// Gọi matNa[i] là mặt nạ cho biết màu nào xuất hiện lẻ lần trong i miếng đầu. Đoạn (l, r]
// dùng được khi matNa[l] và matNa[r] khác nhau đúng một bit. Với mỗi r, thử 30 bit và tìm
// vị trí l nhỏ nhất có mặt nạ tương ứng trong bảng băm.

#include <bits/stdc++.h>
using namespace std;

const int CO = 1 << 18;    // kích thước bảng băm

int khoa[CO], viTri[CO], luot[CO], luotNay = 0;

// Trả về ô chứa mặt nạ x, hoặc ô trống đầu tiên nếu chưa có x.
int tim(int x) {
    int o = (unsigned)x * 2654435769u >> 14;

    while (luot[o] == luotNay && khoa[o] != x) o = (o + 1) % CO;

    return o;
}

void themNeuChuaCo(int x, int i) {
    int o = tim(x);
    if (luot[o] == luotNay) return;

    luot[o] = luotNay;
    khoa[o] = x;
    viTri[o] = i;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        luotNay++;
        themNeuChuaCo(0, 0);

        int matNa = 0, dapAn = 0;

        for (int r = 1; r <= n; r++) {
            int mau;
            cin >> mau;
            matNa ^= 1 << (mau - 1);

            for (int bit = 0; bit < 30; bit++) {
                int o = tim(matNa ^ (1 << bit));
                if (luot[o] == luotNay) dapAn = max(dapAn, (r - viTri[o] - 1) / 2);
            }

            themNeuChuaCo(matNa, r);
        }

        cout << dapAn << '\n';
    }

    return 0;
}
