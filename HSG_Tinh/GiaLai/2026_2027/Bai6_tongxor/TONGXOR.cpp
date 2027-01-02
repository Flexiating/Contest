// Tổng XOR - cây phân đoạn đếm theo từng bit, O((n + m log n) * 27)
//
// Gọi P_i là XOR của i số đầu. Đoạn con [u..v] có XOR bằng P_{u - 1} xor P_v. Với mỗi bit b, nếu trong các giá trị
// P_{L - 1}, ..., P_R có x giá trị có bit b bằng 1 và y giá trị có bit b bằng 0 thì bit này góp x * y * 2^b.
//
// Mỗi nút của cây lưu XOR của cả đoạn, và với mỗi bit là số tiền tố (tính từ đầu đoạn của nút) có bit đó bằng 1. Khi ghép
// hai nút, các tiền tố của nút phải được XOR thêm giá trị của nút trái, nên nếu nút trái có bit b bằng 1 thì số đếm ở
// nút phải bị đảo lại.

#include <bits/stdc++.h>
using namespace std;

const int SO_BIT = 27;

struct Nut {
    int dai = 0, x = 0;
    array<int, SO_BIT> dem{};
};

Nut ghep(const Nut &t, const Nut &p) {
    Nut kq;
    kq.dai = t.dai + p.dai;
    kq.x = t.x ^ p.x;

    for (int b = 0; b < SO_BIT; b++) {
        bool dao = t.x >> b & 1;
        kq.dem[b] = t.dem[b] + (dao ? p.dai - p.dem[b] : p.dem[b]);
    }

    return kq;
}

Nut tao(int giaTri) {
    Nut kq;
    kq.dai = 1;
    kq.x = giaTri;
    for (int b = 0; b < SO_BIT; b++) kq.dem[b] = giaTri >> b & 1;

    return kq;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    // Cây dạng vòng lặp cần số lá là lũy thừa của 2 để mỗi nút ứng với một đoạn liên tiếp.
    int la = 1;
    while (la < n) la *= 2;
    vector<Nut> cay(2 * la);

    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        cay[la + i] = tao(a);
    }
    for (int i = la - 1; i >= 1; i--) cay[i] = ghep(cay[2 * i], cay[2 * i + 1]);

    while (m--) {
        int loai, l, r;
        cin >> loai >> l >> r;

        if (loai == 1) {
            int i = la + l - 1;
            cay[i] = tao(r);
            for (i /= 2; i >= 1; i /= 2) cay[i] = ghep(cay[2 * i], cay[2 * i + 1]);
            continue;
        }

        Nut trai, phai;
        for (int i = la + l - 1, j = la + r; i < j; i /= 2, j /= 2) {
            if (i & 1) trai = ghep(trai, cay[i++]);
            if (j & 1) phai = ghep(cay[--j], phai);
        }

        Nut doan = ghep(trai, phai);
        long long ketQua = 0;

        // Thêm tiền tố rỗng P_{L - 1}, mọi bit bằng 0.
        for (int b = 0; b < SO_BIT; b++) {
            ketQua += (long long)doan.dem[b] * (doan.dai - doan.dem[b] + 1) << b;
        }

        cout << ketQua << '\n';
    }

    return 0;
}
