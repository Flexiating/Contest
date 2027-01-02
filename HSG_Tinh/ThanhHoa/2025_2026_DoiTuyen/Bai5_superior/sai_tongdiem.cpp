// Sai: so sánh tổng điểm.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<int> M(k);
    for (int &x : M) cin >> x;

    vector<long long> tong(n, 0);

    for (auto &t : tong) {
        for (int j = 0; j < k; j++) {
            int x;
            cin >> x;
            t += x;
        }
    }

    vector<long long> s = tong;
    sort(s.begin(), s.end());

    for (long long t : tong) cout << lower_bound(s.begin(), s.end(), t) - s.begin() << '\n';

    return 0;
}
