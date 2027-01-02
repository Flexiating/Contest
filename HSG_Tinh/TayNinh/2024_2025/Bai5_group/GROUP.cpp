// Đánh giá hiệu quả kinh doanh - cây phân đoạn, O((n + q) log n)
//
// Trong một nhóm, chỉ cần giữ đoạn từ số nhỏ nhất tới số lớn nhất. Xét các hiệu
// d_i = a_(i+1) - a_i: kết quả là tổng lớn nhất của |d_i| khi chọn một số hiệu, sao
// cho hai hiệu kề nhau cùng được chọn thì phải cùng dấu. (Nếu khác dấu thì phần tử
// ở giữa sẽ phải thuộc cả hai nhóm.)
//
// Mỗi nút lưu tot[x][y]: tổng lớn nhất khi hiệu đầu được chọn (x = 1) hay không và
// hiệu cuối được chọn (y = 1) hay không. Cộng x cho đoạn [l, r] chỉ làm đổi hai hiệu.

#include <bits/stdc++.h>
using namespace std;

const long long KHONG_THE = LLONG_MIN / 4;

struct Nut {
    long long tot[2][2];
};

int soHieu;
vector<long long> d;
vector<Nut> cay;

void capNhatLa(int nut, int i) {
    cay[nut] = {{{0, KHONG_THE}, {KHONG_THE, llabs(d[i])}}};
}

void gop(int nut, int giua) {
    const Nut &trai = cay[2 * nut], &phai = cay[2 * nut + 1];

    bool khacDau = (d[giua] > 0 && d[giua + 1] < 0) || (d[giua] < 0 && d[giua + 1] > 0);

    for (int x = 0; x < 2; x++) {
        for (int y = 0; y < 2; y++) {
            long long tot = KHONG_THE;

            for (int u = 0; u < 2; u++) {
                for (int v = 0; v < 2; v++) {
                    if (u == 1 && v == 1 && khacDau) continue;
                    tot = max(tot, trai.tot[x][u] + phai.tot[v][y]);
                }
            }

            cay[nut].tot[x][y] = max(tot, KHONG_THE);
        }
    }
}

void dung(int nut, int l, int r) {
    if (l == r) {
        capNhatLa(nut, l);
        return;
    }

    int giua = (l + r) / 2;

    dung(2 * nut, l, giua);
    dung(2 * nut + 1, giua + 1, r);
    gop(nut, giua);
}

void capNhat(int nut, int l, int r, int i) {
    if (l == r) {
        capNhatLa(nut, l);
        return;
    }

    int giua = (l + r) / 2;

    if (i <= giua) capNhat(2 * nut, l, giua, i);
    else capNhat(2 * nut + 1, giua + 1, r, i);

    gop(nut, giua);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    // d[i] = a[i + 1] - a[i], với i từ 1 tới n - 1.
    soHieu = n - 1;
    d.assign(n + 1, 0);
    for (int i = 1; i <= soHieu; i++) d[i] = a[i + 1] - a[i];

    cay.resize(4 * n + 4);
    if (soHieu > 0) dung(1, 1, soHieu);

    while (q--) {
        int loai;
        cin >> loai;

        if (loai == 1) {
            int l, r;
            long long x;
            cin >> l >> r >> x;

            if (l > 1) {
                d[l - 1] += x;
                capNhat(1, 1, soHieu, l - 1);
            }

            if (r < n) {
                d[r] -= x;
                capNhat(1, 1, soHieu, r);
            }
        } else {
            long long totNhat = 0;

            if (soHieu > 0) {
                for (auto &dong : cay[1].tot) {
                    for (long long x : dong) totNhat = max(totNhat, x);
                }
            }

            cout << totNhat << '\n';
        }
    }

    return 0;
}
