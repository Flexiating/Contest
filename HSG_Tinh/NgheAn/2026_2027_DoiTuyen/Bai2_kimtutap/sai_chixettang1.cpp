// Sai: cho rằng từ tầng 2 trở lên khối nào cũng trắng.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<string> m(n);
    for (string &s : m) cin >> s;

    while (q--) {
        int h, x, y;
        cin >> h >> x >> y;

        bool den = h == 1 && m[x][y] == m[x + 1][y + 1] && m[x + 1][y] == m[x][y + 1] &&
                   m[x][y] != m[x + 1][y];

        cout << den << '\n';
    }

    return 0;
}
