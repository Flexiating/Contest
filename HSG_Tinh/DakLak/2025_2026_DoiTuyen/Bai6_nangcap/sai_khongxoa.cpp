// Sai: chỉ cập nhật khi có giá trị nhỏ hơn, quên rằng giá trị nhỏ nhất có thể tăng lên.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<long long> a(n + 1);
    long long w = LLONG_MAX;
    for (int i = 1; i <= n; i++) cin >> a[i], w = min(w, a[i]);

    while (m--) {
        long long loai, u, v;
        cin >> loai >> u >> v;

        if (loai == 1) a[u] = v, w = min(w, v);
        else cout << (u == v ? 0 : min(a[u] * a[v], w * (a[u] + a[v]))) << '\n';
    }

    return 0;
}
