// Lời giải trâu: với mỗi khoảng giữa hai mốc thời gian, sắp xếp lại các hiệu. O(N^2 log N).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);

    vector<long long> a(n), b(n), s(n), f(n), moc;

    for (int i = 0; i < n; i++) {
        scanf("%lld %lld %lld %lld", &a[i], &b[i], &s[i], &f[i]);
        moc.push_back(s[i]);
        moc.push_back(f[i]);
    }

    sort(moc.begin(), moc.end());

    long long ketQua = 0;

    for (size_t t = 0; t + 1 < moc.size(); t++) {
        vector<long long> hieu;
        long long tong = 0;

        for (int i = 0; i < n; i++) {
            if (s[i] <= moc[t] && moc[t + 1] <= f[i]) {
                tong += b[i];
                hieu.push_back(a[i] - b[i]);
            }
        }

        sort(hieu.rbegin(), hieu.rend());
        for (int i = 0; i < m && i < (int)hieu.size(); i++) tong += max(0LL, hieu[i]);

        ketQua += tong * (moc[t + 1] - moc[t]);
    }

    printf("%lld\n", ketQua);

    return 0;
}
