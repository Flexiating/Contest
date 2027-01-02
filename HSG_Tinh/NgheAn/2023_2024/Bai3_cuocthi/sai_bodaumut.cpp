// Sai: không tính người đứng đúng ở vị trí B.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> x(n);
    for (int &v : x) cin >> v;
    sort(x.begin(), x.end());

    while (q--) {
        int a, b;
        cin >> a >> b;
        cout << lower_bound(x.begin(), x.end(), b) - lower_bound(x.begin(), x.end(), a) << '\n';
    }

    return 0;
}
