// Sai: lấy k - 1 bông đẹp nhất, mỗi bông một bó, phần còn lại gộp chung lấy bông nhỏ nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<long long> a(n);
    for (auto &x : a) cin >> x;

    sort(a.begin(), a.end());

    long long tong = a[0];
    for (int i = 0; i < k - 1; i++) tong += a[n - 1 - i];

    cout << tong << endl;

    return 0;
}
