// SAI: màu đã mất tính đẹp thì coi như không đẹp mãi.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q, t = 0;
    cin >> n >> q;
    map<pair<int, int>, int> b;
    vector<int> s(100001), x(100001);
    while (q--) {
        char l;
        int u, v, c;
        cin >> l >> u >> v >> c;
        if (!x[c]) t -= s[c];
        int d = l == '+' ? 1 : -1;
        s[c] += d;
        if ((b[{u, c}] += d) > 1) x[c] = 1;
        if ((b[{v, c}] += d) > 1) x[c] = 1;
        if (!x[c]) t += s[c];
        cout << t << '\n';
    }
}
