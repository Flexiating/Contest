// Biến đổi - lời giải trâu O(N^2): sắp xếp chọn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, x, y;
    cin >> n >> x >> y;
    vector<int> a(n);
    for (int &v : a) cin >> v, v += v & 1 ? x : -y;

    for (int v : a) cout << v << ' ';
    cout << '\n';

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) if (a[j] < a[i]) swap(a[i], a[j]);
        cout << a[i] << ' ';
    }
    cout << '\n';
}
