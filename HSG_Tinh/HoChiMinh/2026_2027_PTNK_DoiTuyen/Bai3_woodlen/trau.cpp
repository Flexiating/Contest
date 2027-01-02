// WOODLEN - lời giải trâu: với mỗi k, thử mọi cách chia số lần cưa cho các thanh.

#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<long long> a;
long long kq;

void thu(int i, int con, long long lo, long long hi) {
    if (hi - lo >= kq && i) return;
    if (i == n) { if (con == 0) kq = hi - lo; return; }
    for (int c = 1; c <= con + 1 && c <= a[i]; c++) thu(i + 1, con - c + 1, min(lo, a[i] / c), max(hi, (a[i] + c - 1) / c));
}

int main() {
    cin >> n >> m;
    a.resize(n);
    for (auto &x : a) cin >> x;
    for (int k = 1; k <= m; k++) { kq = 4e18; thu(0, k, 4e18, 0); cout << kq << ' '; }
    cout << '\n';
}
