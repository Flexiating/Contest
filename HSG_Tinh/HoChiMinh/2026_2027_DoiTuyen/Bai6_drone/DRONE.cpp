// Chi phí giữa các trạm - O((N log N + K) log C + K log K)
//
// Đổi toạ độ u = x + y, v = x - y thì khoảng cách Manhattan thành
// max(|du|, |dv|).
//
// Liệt kê các cặp có khoảng cách không quá D: quét các trạm theo u tăng dần,
// giữ trong một tập các trạm có u cách không quá D, sắp theo v. Với mỗi trạm
// mới, duyệt các trạm trong tập có v lệch không quá D. Dừng ngay khi đủ K cặp.
//
// Chặt nhị phân D nhỏ nhất có ít nhất K cặp. Các cặp có khoảng cách nhỏ hơn D
// ít hơn K, liệt kê và sắp xếp; phần còn thiếu đều bằng D.

#include <bits/stdc++.h>
using namespace std;

int n, k;
vector<pair<long long, long long>> tram;   // (u, v), sắp theo u

// Các khoảng cách không quá d, dừng khi đủ gioiHan.
vector<long long> lietKe(long long d, int gioiHan) {
    vector<long long> ketQua;
    set<pair<long long, int>> tap;
    int trai = 0;

    for (int i = 0; i < n; i++) {
        auto [u, v] = tram[i];

        while (u - tram[trai].first > d) {
            tap.erase({tram[trai].second, trai});
            trai++;
        }

        for (auto it = tap.lower_bound({v - d, -1}); it != tap.end() && it->first <= v + d; ++it) {
            long long du = u - tram[it->second].first;
            long long dv = llabs(v - it->first);

            ketQua.push_back(max(du, dv));

            if ((int) ketQua.size() == gioiHan) return ketQua;
        }

        tap.insert({v, i});
    }

    return ketQua;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> k;
    tram.resize(n);

    for (auto &[u, v] : tram) {
        long long x, y;
        cin >> x >> y;

        u = x + y;
        v = x - y;
    }

    sort(tram.begin(), tram.end());

    long long thap = 0, cao = 4'000'000'000LL;

    while (thap < cao) {
        long long giua = (thap + cao) / 2;

        if ((int) lietKe(giua, k).size() == k) cao = giua;
        else                                   thap = giua + 1;
    }

    vector<long long> dapAn;
    if (thap > 0) dapAn = lietKe(thap - 1, k);

    sort(dapAn.begin(), dapAn.end());
    dapAn.resize(k, thap);

    for (long long x : dapAn) cout << x << '\n';

    return 0;
}
