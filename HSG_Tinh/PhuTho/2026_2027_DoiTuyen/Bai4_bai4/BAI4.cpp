// Bàn tròn - công thức đếm đường đi trên đồ thị đầy đủ, O((T + tổng m) log n)
//
// Từ một ghế đã có màu, đi d bước, mỗi bước đổi sang một trong k - 1 màu khác. Số cách để ghế cuối có một màu cho trước là
//     cung(d) = ((k - 1)^d + (-1)^d * (k - 1)) / k  nếu màu đó trùng màu xuất phát,
//     khac(d) = ((k - 1)^d - (-1)^d) / k            nếu khác màu xuất phát.
//
// Nếu không có ghế nào tô sẵn, chọn màu cho ghế 1 rồi đi một vòng n bước về đúng màu đó: k * cung(n). Ngược lại, hai ghế tô sẵn
// liền nhau trên vòng tròn cho một thừa số độc lập. Khi m = 1, ghế đó ghép với chính nó sau n bước.

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;

long long luyThua(long long a, long long b) {
    long long kq = 1;
    for (a %= MOD; b > 0; b /= 2) {
        if (b % 2 == 1) kq = kq * a % MOD;
        a = a * a % MOD;
    }
    return kq;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        long long n, k;
        int m;
        cin >> n >> k >> m;

        vector<pair<long long, int>> ghe(m);
        for (auto &[p, c] : ghe) cin >> p >> c;
        sort(ghe.begin(), ghe.end());

        long long nghichDaoK = luyThua(k, MOD - 2);

        auto soCach = [&](long long d, bool cungMau) {
            long long tong = luyThua(k - 1, d);
            long long dau = d % 2 == 0 ? 1 : MOD - 1;

            if (cungMau) tong += dau * (k - 1) % MOD;
            else tong += MOD - dau;
            return tong % MOD * nghichDaoK % MOD;
        };

        long long ketQua = 1;
        if (m == 0) {
            ketQua = k * soCach(n, true) % MOD;
        } else {
            for (int i = 0; i < m; i++) {
                int j = (i + 1) % m;
                long long d = ghe[j].first - ghe[i].first;
                if (d <= 0) d += n;
                ketQua = ketQua * soCach(d, ghe[i].second == ghe[j].second) % MOD;
            }
        }

        cout << ketQua << '\n';
    }

    return 0;
}
