// Chậm: với mỗi điểm dừng, sắp xếp lại các trò đã qua, O(n^2 log n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, t, a, b;
    cin >> n >> t >> a >> b;

    vector<long long> k(n);
    for (auto &x : k) cin >> x;

    long long dapAn = 0;

    for (long long i = 1; i <= n && i * b <= t; i++) {
        vector<long long> v(k.begin(), k.begin() + i);
        sort(v.rbegin(), v.rend());

        long long so = min(i, (t - i * b) / (a - b));
        dapAn = max(dapAn, accumulate(v.begin(), v.begin() + so, 0LL));
    }

    cout << dapAn << endl;

    return 0;
}
