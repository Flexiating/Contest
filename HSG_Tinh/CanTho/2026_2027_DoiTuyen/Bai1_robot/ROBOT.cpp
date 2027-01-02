// Robot vận chuyển - O(L + K)
//
// Theo chuỗi lệnh, robot đi qua các vị trí lệch so với chỗ xuất phát từ -trai
// tới +phai, và đi qua mọi vị trí ở giữa. Vậy xuất phát ở s là hợp lệ khi đoạn
// [s - trai, s + phai] nằm trong [1, n] và không chứa ô cấm.
//
// Các ô cấm chia đường ray thành những khoảng trống. Khoảng trống dài d có
// d - (trai + phai) cách đặt đoạn trên, nếu số này dương.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    string lenh;
    cin >> n >> k >> lenh;

    int viTri = 0, trai = 0, phai = 0;

    for (char c : lenh) {
        viTri += (c == 'R' ? 1 : -1);

        trai = max(trai, -viTri);
        phai = max(phai, viTri);
    }

    int dapAn = 0, oCamTruoc = 0;

    for (int i = 0; i <= k; i++) {
        int oCam = n + 1;   // sau ô cấm cuối cùng là mép phải
        if (i < k) cin >> oCam;

        int dai = oCam - oCamTruoc - 1;

        dapAn += max(0, dai - (trai + phai));
        oCamTruoc = oCam;
    }

    cout << dapAn << '\n';

    return 0;
}
