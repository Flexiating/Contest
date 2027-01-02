// Sai: tách k - 1 ngày có rủi ro nhỏ nhất thành các giai đoạn riêng, quên rằng các giai đoạn
// phải là đoạn liên tiếp.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;

    vector<long long> a(n);
    for (auto &x : a) cin >> x;

    sort(a.begin(), a.end());

    long long tong = a[n - 1];
    for (int i = 0; i < k - 1; i++) tong += a[i];

    cout << tong << endl;

    return 0;
}
