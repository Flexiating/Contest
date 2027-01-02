// Sai: tham lam, thêm linh kiện vào nhóm cuối nếu rẻ hơn mở nhóm mới.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long x;
    cin >> n >> x;

    long long nhom = 0, tong = 0;

    for (int i = 0; i < n; i++) {
        long long w;
        cin >> w;

        if (i > 0 && (nhom + w) * (nhom + w) <= nhom * nhom + w * w + x) {
            nhom += w;
        } else {
            tong += nhom * nhom;
            tong += x;
            nhom = w;
        }
    }

    cout << tong + nhom * nhom << endl;

    return 0;
}
