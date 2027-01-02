// Hệ thống - cây Fenwick, O((n + q) log n)
//
// Bình phương của một tổng gồm bình phương từng số và hai lần mỗi tích a_i * a_j:
//     (a_L + ... + a_R)^2 = (a_L^2 + ... + a_R^2) + 2 * S(L, R).
//
// Vậy chỉ cần lấy nhanh tổng và tổng bình phương của một đoạn, mỗi loại một cây.

#include <bits/stdc++.h>
using namespace std;

const int MOD = 1'000'000'007;
const int NGHICH_DAO_2 = (MOD + 1) / 2;

struct Fenwick {
    vector<long long> cay;

    explicit Fenwick(int n) : cay(n + 1, 0) {}

    void cong(int i, long long x) {
        for (; i < (int)cay.size(); i += i & -i) cay[i] += x;
    }

    long long tongDau(int i) const {
        long long tong = 0;

        for (; i > 0; i -= i & -i) tong += cay[i];
        return tong;
    }

    long long tongDoan(int l, int r) const {
        return tongDau(r) - tongDau(l - 1);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<long long> a(n + 1, 0);
    Fenwick tong(n), binhPhuong(n);

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        tong.cong(i, a[i]);
        binhPhuong.cong(i, a[i] * a[i]);
    }

    while (q--) {
        int loai, x, y;
        cin >> loai >> x >> y;

        if (loai == 1) {
            tong.cong(x, y - a[x]);
            binhPhuong.cong(x, 1LL * y * y - a[x] * a[x]);
            a[x] = y;
        } else {
            long long s = tong.tongDoan(x, y) % MOD;
            long long b = binhPhuong.tongDoan(x, y) % MOD;

            cout << (s * s + MOD - b) % MOD * NGHICH_DAO_2 % MOD << '\n';
        }
    }

    return 0;
}
