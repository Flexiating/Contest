// SAI: sắp theo x rồi chỉ so mỗi trạm với 20 trạm liền trước.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<pair<long long, long long>> a(n);
    for (auto &[x, y] : a) cin >> x >> y;
    sort(a.begin(), a.end());

    vector<long long> d;
    for (int i = 0; i < n; i++)
        for (int j = max(0, i - 20); j < i; j++) d.push_back(a[i].first - a[j].first + llabs(a[i].second - a[j].second));
    sort(d.begin(), d.end());
    for (int i = 0; i < k; i++) cout << (i < (int) d.size() ? d[i] : -1) << '\n';
}
