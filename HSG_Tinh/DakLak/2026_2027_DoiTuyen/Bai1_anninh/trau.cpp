// Lời giải trâu: kiểm tra từng xâu con.

#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    int q;
    cin >> s >> q;

    while (q--) {
        int u, v;
        long long dem = 0;
        cin >> u >> v;

        for (int i = u - 1; i < v; i++) {
            for (int j = i; j < v; j++) {
                int a = i, b = j;
                while (a < b && s[a] == s[b]) a++, b--;
                dem += a >= b;
            }
        }

        cout << dem << '\n';
    }

    return 0;
}
