// Sai: mỗi lần tách riêng quả nhỏ hơn ở hai đầu dãy.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<long long> a(n);
    for (auto &x : a) cin >> x;
    int l = 0, r = n - 1;
    long long s = 0;
    while (--k) s += a[l] <= a[r] ? a[l++] : a[r--];
    cout << s + *max_element(a.begin() + l, a.begin() + r + 1) << '\n';
    return 0;
}
