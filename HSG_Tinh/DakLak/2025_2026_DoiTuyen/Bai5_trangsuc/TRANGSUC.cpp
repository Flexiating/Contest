// Trang sức - sắp xếp và quy hoạch động trạng thái, O(N log N + N 2^X X)
//
// Nếu đã biết những viên nào dùng cho nhẫn thì dây chuyền sẽ lấy Y viên có b lớn nhất trong các viên còn lại. Vì vậy
// sắp các viên giảm dần theo b rồi xét lần lượt.
//
// f[tap] là giá trị lớn nhất khi đã xét một số viên đầu, các nhẫn trong tap đã có đá. Khi xét viên thứ i (từ 0), số
// viên đứng trước không dùng cho nhẫn là i - |tap|. Nếu số này nhỏ hơn Y thì viên i được đưa vào dây chuyền.

#include <bits/stdc++.h>
using namespace std;

const long long AM_VO_CUNG = -4e18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, X, Y;
    cin >> n >> X >> Y;

    vector<long long> b(n);
    for (long long &x : b) cin >> x;

    vector<vector<int>> a(n, vector<int>(X));

    for (auto &hang : a) {
        for (int &x : hang) cin >> x;
    }

    vector<int> thuTu(n);
    iota(thuTu.begin(), thuTu.end(), 0);
    sort(thuTu.begin(), thuTu.end(), [&](int x, int y) { return b[x] > b[y]; });

    vector<long long> f(1 << X, AM_VO_CUNG);
    f[0] = 0;

    for (int i = 0; i < n; i++) {
        int vien = thuTu[i];

        // Duyệt tap giảm dần để f[tap bỏ đi một nhẫn] vẫn là giá trị của i viên đầu
        for (int tap = (1 << X) - 1; tap >= 0; tap--) {
            long long tot = f[tap];
            int daQua = i - __builtin_popcount(tap);

            if (tot > AM_VO_CUNG && daQua < Y) tot += b[vien];

            for (int j = 0; j < X; j++) {
                if (!(tap >> j & 1)) continue;

                long long truoc = f[tap ^ (1 << j)];
                if (truoc > AM_VO_CUNG) tot = max(tot, truoc + a[vien][j]);
            }

            f[tap] = tot;
        }
    }

    cout << f.back() << endl;

    return 0;
}
