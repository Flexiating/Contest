// Tích ba số - O((N + Q) log N)
//
// Tích lớn nhất của ba số chỉ có thể là:
//   - tích ba số lớn nhất, hoặc
//   - số lớn nhất nhân với hai số nhỏ nhất (khi có hai số âm).
//
// Cây phân đoạn lưu ba số lớn nhất và hai số nhỏ nhất của mỗi đoạn.

#include <bits/stdc++.h>
using namespace std;

const int VO_CUNG = 1'000'000'000;

struct Nut {
    int lon[3] = {-VO_CUNG, -VO_CUNG, -VO_CUNG};    // giảm dần
    int nho[2] = {VO_CUNG, VO_CUNG};                // tăng dần

    void them(int x) {
        for (int &y : lon) {
            if (x > y) swap(x, y);
        }
    }

    void themNho(int x) {
        for (int &y : nho) {
            if (x < y) swap(x, y);
        }
    }

    void gop(const Nut &khac) {
        for (int x : khac.lon) them(x);
        for (int x : khac.nho) themNho(x);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<Nut> cay(2 * n);

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;

        cay[n + i].them(x);
        cay[n + i].themNho(x);
    }

    for (int i = n - 1; i >= 1; i--) {
        cay[i] = cay[2 * i];
        cay[i].gop(cay[2 * i + 1]);
    }

    while (q--) {
        int l, r;
        cin >> l >> r;

        Nut doan;

        // Lấy các nút phủ vừa đúng nửa khoảng [l - 1, r).
        for (l += n - 1, r += n; l < r; l /= 2, r /= 2) {
            if (l % 2 == 1) doan.gop(cay[l++]);
            if (r % 2 == 1) doan.gop(cay[--r]);
        }

        long long baLon = 1LL * doan.lon[0] * doan.lon[1] * doan.lon[2];
        long long haiNho = 1LL * doan.nho[0] * doan.nho[1] * doan.lon[0];

        cout << max(baLon, haiNho) << '\n';
    }

    return 0;
}
