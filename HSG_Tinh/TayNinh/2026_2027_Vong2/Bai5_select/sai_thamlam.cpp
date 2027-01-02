// SAI: tham lam theo tỉ số giá trị trên chi phí.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, kq = 0;
    long long b;
    cin >> n >> b;
    vector<long long> c(n + 2), v(n + 2);
    vector<int> p, d(n + 2);
    for (int i = 1; i <= n; i++) cin >> c[i] >> v[i], p.push_back(i);
    sort(p.begin(), p.end(), [&](int x, int y) { return (__int128) v[x] * c[y] > (__int128) v[y] * c[x]; });
    for (int i : p) if (!d[i - 1] && !d[i + 1] && c[i] <= b) b -= c[i], d[i] = 1, kq += v[i];
    cout << kq << '\n';
}
