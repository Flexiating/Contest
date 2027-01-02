// WOODLEN - O((N + M) log N)
//
// Cưa thanh a thành c mảnh thì các mảnh dài từ floor(a / c) tới ceil(a / c). Cần chọn
// các c_i có tổng T = N + k sao cho mọi mảnh nằm trong [L, U] với U - L nhỏ nhất.
//
// Cận dưới L cho c_i <= floor(a_i / L). Đặt
//     tren(L) = max ceil(a_i / floor(a_i / L)): cận trên nhỏ nhất đi được với L,
//     toiDa(L) = tổng floor(a_i / L): số mảnh nhiều nhất.
// Cận trên U cho c_i >= ceil(a_i / U). Đặt duoi(T) là U nhỏ nhất có tổng
// ceil(a_i / U) không quá T. Khi đó đáp án với T là
//     min của max(tren(L), duoi(T)) - L, trên các L có toiDa(L) >= T.
//
// Duyệt L giảm dần thì tren(L) giảm, toiDa(L) tăng. Chỉ các L mà một giá trị
// floor(a_i / L) thay đổi mới đáng xét, và có thể dừng khi toiDa đủ lớn và
// tren(L) <= duoi(N + M); tren(L) <= 2L nên số lần thay đổi vẫn cỡ N + M.
//
// Với mỗi T, gọi L* là L lớn nhất có tren(L) <= duoi(T). Với các L từ L* trở
// xuống thì L* tốt nhất; với các L lớn hơn cần min(tren(L) - L). Khi T tăng, cả
// hai đầu của khoảng này chỉ đi về một phía nên dùng cửa sổ trượt.

#include <bits/stdc++.h>
using namespace std;

struct MocL {
    long long l, tren, toiDa;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<long long> a(n);
    for (long long &x : a) cin >> x;

    // duoi[k]: mỗi lần cưa thêm thì cưa thanh có mảnh dài nhất.
    vector<long long> duoi(m + 1);
    vector<long long> soManh(n, 1);
    priority_queue<pair<long long, int>> daiNhat;

    for (int i = 0; i < n; i++) daiNhat.push({a[i], i});

    for (int k = 0; k <= m; k++) {
        auto [dai, i] = daiNhat.top();
        duoi[k] = dai;

        daiNhat.pop();
        soManh[i]++;
        daiNhat.push({(a[i] + soManh[i] - 1) / soManh[i], i});
    }

    // Liệt kê các L đáng xét, từ lớn tới nhỏ.
    vector<MocL> moc;
    long long l = *min_element(a.begin(), a.end());
    long long tong = 0;

    priority_queue<pair<long long, int>> trenCung;   // (ceil(a_i / c_i), i), có thể đã cũ
    priority_queue<pair<long long, int>> keTiep;     // (L tiếp theo làm c_i tăng, i)

    for (int i = 0; i < n; i++) {
        soManh[i] = a[i] / l;
        tong += soManh[i];

        trenCung.push({(a[i] + soManh[i] - 1) / soManh[i], i});
        keTiep.push({a[i] / (soManh[i] + 1), i});
    }

    while (true) {
        while (true) {   // bỏ các giá trị cũ
            auto [dai, i] = trenCung.top();
            if (dai == (a[i] + soManh[i] - 1) / soManh[i]) break;
            trenCung.pop();
        }

        moc.push_back({l, trenCung.top().first, tong});

        if ((tong >= n + m && trenCung.top().first <= duoi[m]) || keTiep.top().first == 0) break;

        l = keTiep.top().first;

        while (keTiep.top().first == l) {
            int i = keTiep.top().second;
            keTiep.pop();

            long long moi = a[i] / l;
            tong += moi - soManh[i];
            soManh[i] = moi;

            trenCung.push({(a[i] + moi - 1) / moi, i});
            keTiep.push({a[i] / (moi + 1), i});
        }
    }

    deque<int> cuaSo;    // các mốc có tren - l tăng dần
    int sao = 0;         // mốc ứng với L*
    int dau = 0;         // mốc đầu tiên đủ số mảnh

    auto doLech = [&](int j) { return moc[j].tren - moc[j].l; };

    for (int k = 1; k <= m; k++) {
        while (moc[dau].toiDa < n + k) dau++;

        while (sao < (int) moc.size() && moc[sao].tren > duoi[k]) {
            while (!cuaSo.empty() && doLech(cuaSo.back()) >= doLech(sao)) cuaSo.pop_back();
            cuaSo.push_back(sao);
            sao++;
        }

        while (!cuaSo.empty() && cuaSo.front() < dau) cuaSo.pop_front();

        long long dapAn = duoi[k] - moc[max(sao, dau)].l;
        if (!cuaSo.empty()) dapAn = min(dapAn, doLech(cuaSo.front()));

        cout << dapAn << " \n"[k == m];
    }

    return 0;
}
