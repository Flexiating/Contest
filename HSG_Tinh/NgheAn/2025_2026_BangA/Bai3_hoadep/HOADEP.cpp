// Hoa đẹp - ba lô đếm số cách, bỏ bớt món khỏi ba lô
//
// Gọi H = N / 2. Một cách xếp đẹp gồm hai phần:
//   1. chọn tập màu đứng ở nửa trái sao cho tổng số chậu đúng bằng H;
//   2. xếp các chậu trong mỗi nửa. Số cách xếp luôn là H! * H! / (c1! * c2! * ...), không phụ
//      thuộc tập màu đã chọn.
//
// Với truy vấn có hai màu u, v khác nhau, cần đếm số tập có u, v cùng phía. Nếu cả hai ở nửa
// trái thì các màu còn lại góp H - c[u] - c[v] chậu vào nửa trái; nếu cả hai ở nửa phải thì số
// cách bằng như vậy do đối xứng. Hai màu giống nhau thì mọi tập đều được.
//
// Bảng ba lô bỏ món u: g[s] = f[s] - g[s - c[u]]. Bỏ tiếp món v và chỉ cần một giá trị nên
// tính theo chuỗi g[t] - g[t - c[v]] + g[t - 2 c[v]] - ...

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;

long long luyThua(long long x, long long mu) {
    long long kq = 1;

    for (; mu > 0; mu /= 2) {
        if (mu % 2 == 1) kq = kq * x % MOD;
        x = x * x % MOD;
    }

    return kq;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    int n = s.size(), nua = n / 2;

    vector<long long> giaiThua(n + 1, 1);
    for (int i = 1; i <= n; i++) giaiThua[i] = giaiThua[i - 1] * i % MOD;

    vector<int> dem(128, 0);
    for (char c : s) dem[c]++;

    long long cachXep = giaiThua[nua] * giaiThua[nua] % MOD;
    vector<long long> f(nua + 1, 0);
    f[0] = 1;

    for (int c = 0; c < 128; c++) {
        if (dem[c] == 0) continue;

        cachXep = cachXep * luyThua(giaiThua[dem[c]], MOD - 2) % MOD;

        for (int t = nua; t >= dem[c]; t--) f[t] = (f[t] + f[t - dem[c]]) % MOD;
    }

    vector<vector<long long>> dapAn(128, vector<long long>(128, 0));

    for (int u = 0; u < 128; u++) {
        if (dem[u] == 0) continue;

        vector<long long> g = f;
        for (int t = dem[u]; t <= nua; t++) g[t] = (g[t] - g[t - dem[u]] + MOD) % MOD;

        for (int v = 0; v < 128; v++) {
            if (dem[v] == 0) continue;

            long long soTap = 0;

            if (u == v) {
                soTap = f[nua];
            } else {
                long long dau = 1;

                for (int t = nua - dem[u] - dem[v]; t >= 0; t -= dem[v]) {
                    soTap += dau * g[t];
                    dau = -dau;
                }

                soTap = (soTap % MOD + MOD) * 2 % MOD;
            }

            dapAn[u][v] = soTap * cachXep % MOD;
        }
    }

    int q;
    cin >> q;

    while (q--) {
        int x, y;
        cin >> x >> y;
        cout << dapAn[s[x - 1]][s[y - 1]] << '\n';
    }

    return 0;
}
