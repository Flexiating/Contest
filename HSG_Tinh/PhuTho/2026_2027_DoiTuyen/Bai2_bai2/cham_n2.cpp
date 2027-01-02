// Chậm: với mỗi dải giữa hai mốc x liền nhau, quét lại mọi hình theo y, O(n^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> x;
    vector<array<int, 4>> e;
    while (n--) {
        int a, b, c, d;
        cin >> a >> b >> c >> d;
        x.push_back(a), x.push_back(c);
        e.push_back({b, 1, a, c}), e.push_back({d, -1, a, c});
    }
    sort(x.begin(), x.end());
    sort(e.begin(), e.end());
    long long kq = 0;
    for (size_t i = 1; i < x.size(); i++) {
        if (x[i] == x[i - 1]) continue;
        long long s = 0;
        int dem = 0, tr = 0;
        for (auto &[y, d, a, c] : e) if (a <= x[i - 1] && x[i] <= c) {
            if (dem >= k) s += y - tr;
            dem += d, tr = y;
        }
        kq += s * (x[i] - x[i - 1]);
    }
    cout << kq << '\n';
    return 0;
}
