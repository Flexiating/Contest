// Sai: chỉ xét một hướng đường chéo.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    map<int, int> cuoi[3];
    vector<int> gan(n + 1, 0);

    for (int k = 1; k <= n; k++) {
        int x, y;
        cin >> x >> y;

        int khoa[3] = {x, y, x + y};
        gan[k] = gan[k - 1];

        for (int i = 0; i < 3; i++) {
            gan[k] = max(gan[k], cuoi[i][khoa[i]]);
            cuoi[i][khoa[i]] = k;
        }
    }

    int q;
    cin >> q;

    while (q--) {
        int l, r;
        cin >> l >> r;
        cout << (gan[r] < l ? "Yes" : "No") << '\n';
    }

    return 0;
}
