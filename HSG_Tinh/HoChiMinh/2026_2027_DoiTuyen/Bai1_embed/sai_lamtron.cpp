// SAI: làm tròn xuống nửa khoảng cách, trong khi giá trị đại diện phải nguyên.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<long long> a(n);
    for (auto &x : a) cin >> x;
    sort(a.begin(), a.end());

    long long l = 0, r = a.back();

    while (l < r) {
        long long m = (l + r) / 2, dau = -1e18;
        int dem = 0;

        for (auto x : a) if (x - dau > m) dem++, dau = x;

        if (dem <= k) r = m; else l = m + 1;
    }

    cout << l / 2 << '\n';
}
