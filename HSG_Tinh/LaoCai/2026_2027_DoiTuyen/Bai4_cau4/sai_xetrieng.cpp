// Sai: xét riêng từng cuộc đua, chỉ nhận cuộc đua có tiền thưởng lớn hơn chi phí sửa.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<long long> s(n + 1), c(n + 1), d(n + 2);
    for (int i = 1; i <= n; i++) cin >> c[i], s[i] = s[i - 1] + c[i];
    long long kq = 0;
    while (m--) {
        long long l, r, p;
        cin >> l >> r >> p;
        if (p > s[r] - s[l - 1]) kq += p, d[l]++, d[r + 1]--;
    }
    for (int i = 1; i <= n; i++) d[i] += d[i - 1], kq -= d[i] ? c[i] : 0;
    cout << kq << '\n';
    return 0;
}
