// SAI: luôn bỏ thao tác dài nhất đang phủ vị trí bị vượt.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, bo = 0;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    cin >> m;
    vector<vector<int>> b(n + 2), k(n + 2);
    vector<int> L(m), R(m), x(m);
    for (int i = 0; i < m; i++) cin >> L[i] >> R[i], b[L[i]].push_back(i), k[R[i]].push_back(i);
    priority_queue<pair<int, int>> q;
    int c = 0;
    for (int i = 1; i <= n; i++) {
        for (int j : b[i]) q.push({R[j] - L[j], j}), c++;
        while (c > a[i]) { int j = q.top().second; q.pop(); if (!x[j]) x[j] = 1, c--, bo++; }
        for (int j : k[i]) if (!x[j]) x[j] = 1, c--;
    }
    cout << bo << '\n';
}
