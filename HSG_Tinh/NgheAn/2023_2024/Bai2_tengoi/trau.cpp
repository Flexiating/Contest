// Trâu: thử mọi xâu con liên tiếp.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    map<int, int> dem;

    while (n--) {
        string s;
        cin >> s;

        for (size_t i = 0; i < s.size(); i++) {
            for (size_t j = i; j < s.size(); j++) {
                bool ok = true;

                for (size_t t = i; t <= j; t++) {
                    if (s[t] == 'W' || s[t] == 'A' || s[t] == 'R') ok = false;
                }

                if (ok) dem[j - i + 1]++;
            }
        }
    }

    if (dem.empty()) cout << "NO" << endl;
    else cout << dem.rbegin()->first << ' ' << dem.rbegin()->second << endl;

    return 0;
}
