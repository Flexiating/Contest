// SAI: chỉ cộng các tổng đuôi dương, quên phải đủ K đoạn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<long long> a(n), d;
    for (auto &x : a) cin >> x;
    long long s = 0;
    for (int i = n - 1; i >= 0; i--) { s += a[i]; if (i) d.push_back(s); }
    sort(d.rbegin(), d.rend());
    for (int i = 0; i < k - 1; i++) s += max(0LL, d[i]);
    cout << s << '\n';
}
