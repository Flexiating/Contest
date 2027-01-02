// Sai: lấy số mã khác nhau trong R phần tử đầu trừ số mã khác nhau trong L - 1 phần tử đầu.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> dem(n + 1, 0);
    set<int> daGap;

    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        daGap.insert(x);
        dem[i] = daGap.size();
    }

    while (q--) {
        int l, r;
        cin >> l >> r;
        cout << dem[r] - dem[l - 1] << '\n';
    }

    return 0;
}
