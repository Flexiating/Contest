// Sai: gộp bút của mọi hộp lại rồi mới chia.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, l, r;
    cin >> n >> l >> r;
    long long s = 0;
    for (int i = 0, x; i < n; i++) cin >> x, s += x;

    pair<long long, int> tot = {LLONG_MAX, 0};
    for (int d = l; d <= r; d++) tot = min(tot, {s % d, d});

    cout << tot.first << ' ' << tot.second << '\n';
    return 0;
}
