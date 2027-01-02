// SAI: cho lấy giỏ khi đang giữ giỏ rỗng dù hôm qua không lấy.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, c;
    cin >> n >> m >> c;

    vector<int> f(m + 1, -1);
    f[0] = 0;

    while (n--) {
        int x;
        cin >> x;

        vector<int> g = f;
        for (int j = 0; j <= m; j++) {
            if (f[j] < 0) continue;
            if (j < m) g[j + 1] = max(g[j + 1], f[j] + x);
            if (j > 0 && f[j] >= c) g[j - 1] = max(g[j - 1], f[j] - c);
        }
        f = g;
    }

    cout << f[0] << endl;

    return 0;
}
