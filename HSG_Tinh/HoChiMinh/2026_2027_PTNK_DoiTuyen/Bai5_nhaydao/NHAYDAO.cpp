// Nhảy đảo - O(N log^2 N)
//
// Gọi f[i] là số điểm nhiều nhất khi bắt đầu từ đảo i:
//     f[i] = c_i + max(0, f[j]), với i + a_i <= j <= i + b_i
//                               và h_i + D1 <= h_j <= h_i + D2.
// Tính i từ N về 1, mỗi lần cần giá trị lớn nhất trong một hình chữ nhật (chỉ số,
// độ cao). Dùng cây phân đoạn theo chỉ số; mỗi nút giữ các độ cao trong nút đã sắp
// xếp và một cây phân đoạn nhỏ lấy max theo thứ tự đó.

#include <bits/stdc++.h>
using namespace std;

struct Nut {
    vector<pair<int, int>> cao;   // (độ cao, chỉ số), tăng dần
    vector<long long> lonNhat;    // cây phân đoạn lấy max
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, d1, d2;
    cin >> n >> d1 >> d2;

    vector<int> h(n), a(n), b(n);
    vector<long long> f(n);
    for (int i = 0; i < n; i++) cin >> h[i] >> f[i] >> a[i] >> b[i];

    int soLa = 1;
    while (soLa < n) soLa *= 2;

    vector<Nut> cay(2 * soLa);

    for (int i = 0; i < n; i++) cay[i + soLa].cao = {{h[i], i}};

    for (int x = soLa - 1; x >= 1; x--) {
        auto &trai = cay[2 * x].cao, &phai = cay[2 * x + 1].cao;

        cay[x].cao.resize(trai.size() + phai.size());
        merge(trai.begin(), trai.end(), phai.begin(), phai.end(), cay[x].cao.begin());
    }

    for (Nut &nut : cay) nut.lonNhat.assign(2 * nut.cao.size(), 0);

    auto hoi = [&](const Nut &nut, long long thap, long long cao) {
        int m = nut.cao.size();
        int l = lower_bound(nut.cao.begin(), nut.cao.end(), make_pair((int) thap, -1)) - nut.cao.begin();
        int r = lower_bound(nut.cao.begin(), nut.cao.end(), make_pair((int) cao, INT_MAX)) - nut.cao.begin();

        long long kq = 0;

        for (l += m, r += m; l < r; l /= 2, r /= 2) {
            if (l & 1) kq = max(kq, nut.lonNhat[l++]);
            if (r & 1) kq = max(kq, nut.lonNhat[--r]);
        }

        return kq;
    };

    long long dapAn = 0;

    for (int i = n - 1; i >= 0; i--) {
        int l = i + a[i], r = min(n - 1, i + b[i]);

        if (l <= r) {
            long long thap = (long long) h[i] + d1, cao = (long long) h[i] + d2;
            long long tot = 0;

            for (l += soLa, r += soLa + 1; l < r; l /= 2, r /= 2) {
                if (l & 1) tot = max(tot, hoi(cay[l++], thap, cao));
                if (r & 1) tot = max(tot, hoi(cay[--r], thap, cao));
            }

            f[i] += tot;
        }

        dapAn = max(dapAn, f[i]);

        for (int x = i + soLa; x >= 1; x /= 2) {
            Nut &nut = cay[x];
            int m = nut.cao.size();
            int p = lower_bound(nut.cao.begin(), nut.cao.end(), make_pair(h[i], i)) - nut.cao.begin();

            for (p += m; p >= 1; p /= 2) nut.lonNhat[p] = max(nut.lonNhat[p], f[i]);
        }
    }

    cout << dapAn << '\n';

    return 0;
}
