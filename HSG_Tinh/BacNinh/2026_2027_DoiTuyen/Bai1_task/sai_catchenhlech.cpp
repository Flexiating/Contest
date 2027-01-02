// Sai: luôn cắt ở k - 1 chỗ có chênh lệch lớn nhất giữa hai công việc liền nhau.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<long long> a(n), b(n);
    for (auto &x : a) cin >> x;
    for (auto &x : b) cin >> x;

    vector<pair<long long, int>> d;
    for (int i = 1; i < n; i++) d.push_back({-llabs(a[i] - a[i - 1]) - llabs(b[i] - b[i - 1]), i});
    sort(d.begin(), d.end());
    vector<bool> cat(n + 1);
    for (int i = 0; i < k - 1; i++) cat[d[i].second] = true;
    cat[n] = true;

    long long kq = 0, x = 0, y = 0;
    for (int i = 0; i < n; i++) {
        x = max(x, a[i]), y = max(y, b[i]);
        if (cat[i + 1]) kq += x + y, x = y = 0;
    }
    cout << kq << '\n';
    return 0;
}
