// Sai: đếm cả những xâu đối xứng có tâm trong đoạn nhưng tràn ra ngoài.

#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    int q;
    cin >> s >> q;

    int n = s.size();
    vector<long long> le(n + 1, 0), chan(n + 1, 0);

    for (int i = 0; i < n; i++) {
        int a = 0, b = 0;
        while (a < 500 && i - a >= 0 && i + a < n && s[i - a] == s[i + a]) a++;
        while (b < 500 && i - b >= 0 && i + 1 + b < n && s[i - b] == s[i + 1 + b]) b++;
        le[i + 1] = le[i] + a;
        chan[i + 1] = chan[i] + b;
    }

    while (q--) {
        int u, v;
        cin >> u >> v;
        cout << le[v] - le[u - 1] + chan[v - 1] - chan[u - 1] << '\n';
    }

    return 0;
}
