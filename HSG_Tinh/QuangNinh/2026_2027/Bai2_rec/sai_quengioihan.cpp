// Sai: quên rằng cần cẩu i chỉ chuyển được c_i đơn vị hàng, chỉ kiểm tra tổng các c_i.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    long long m, tong = 0;
    cin >> n >> m;

    vector<long long> s(n), t(n), c(n);
    for (int i = 0; i < n; i++) cin >> s[i] >> t[i] >> c[i], tong += c[i];

    if (tong < m) {
        cout << -1 << '\n';
        return 0;
    }

    long long thap = 0, cao = 1000000001000000000LL;
    while (cao - thap > 1) {
        long long giua = (thap + cao) / 2, dem = 0;
        for (int i = 0; i < n && dem < m; i++) if (giua > s[i]) dem += (giua - s[i]) / t[i];
        (dem >= m ? cao : thap) = giua;
    }

    cout << cao << '\n';
    return 0;
}
