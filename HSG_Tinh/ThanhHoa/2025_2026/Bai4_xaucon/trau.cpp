// Trâu: với mỗi độ dài, đếm số lần xuất hiện của từng xâu con.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    string s;
    cin >> n >> k >> s;

    for (int d = n; d >= 1; d--) {
        map<string, int> dem;

        for (int i = 0; i + d <= n; i++) {
            if (++dem[s.substr(i, d)] >= k) {
                cout << d << endl;
                return 0;
            }
        }
    }

    cout << -1 << endl;

    return 0;
}
