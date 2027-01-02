// Sai: không cho hai lần xuất hiện chồng lên nhau.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    string s;
    cin >> n >> k >> s;

    for (int d = n / k; d >= 1; d--) {
        map<string, pair<int, int>> dem;    // số lần, vị trí được dùng tiếp theo

        for (int i = 0; i + d <= n; i++) {
            auto &x = dem[s.substr(i, d)];

            if (i >= x.second) {
                x.first++;
                x.second = i + d;
            }

            if (x.first >= k) {
                cout << d << endl;
                return 0;
            }
        }
    }

    cout << -1 << endl;

    return 0;
}
