// Trâu: với mỗi d, tính số bút thừa của từng hộp, O(n * (R - L)).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, l, r;
    cin >> n >> l >> r;
    vector<int> a(n);
    for (int &x : a) cin >> x;

    pair<long long, int> tot = {LLONG_MAX, 0};
    for (int d = l; d <= r; d++) {
        long long thua = 0;
        for (int x : a) thua += x % d;
        tot = min(tot, {thua, d});
    }

    cout << tot.first << ' ' << tot.second << '\n';
    return 0;
}
