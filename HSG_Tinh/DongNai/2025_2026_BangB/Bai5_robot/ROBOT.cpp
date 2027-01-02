// Robot - O(N^2)
//
// Độ dài các bước nhảy không tăng, nên ta xét độ dài d từ lớn tới nhỏ. Gọi
// tot[i] là tổng lớn nhất khi đang đứng ở viên i mà mọi bước đã nhảy đều dài
// ít nhất d. Với mỗi d, duyệt i tăng dần:
//     tot[i] = max(tot[i], tot[i - d] + a[i]).
// Duyệt tăng dần cho phép nhảy nhiều bước cùng độ dài d.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<long long> a(n);
    for (auto &x : a) cin >> x;

    const long long AM_VO_CUNG = -4e18;

    vector<long long> tot(n, AM_VO_CUNG);
    tot[0] = a[0];

    for (int d = n - 1; d >= 1; d--) {
        for (int i = d; i < n; i++) {
            if (tot[i - d] != AM_VO_CUNG) tot[i] = max(tot[i], tot[i - d] + a[i]);
        }
    }

    cout << tot[n - 1] << '\n';

    return 0;
}
