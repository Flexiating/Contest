// Lời giải trâu: thử mọi cặp đoạn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<long long> p(n + 1, 0);

    for (int i = 1; i <= n; i++) {
        cin >> p[i];
        p[i] += p[i - 1];
    }

    long long dapAn = LLONG_MIN;

    for (int a = 0; a <= n; a++)
        for (int b = a + 3; b <= n; b += 3)
            for (int c = b; c <= n; c++)
                for (int d = c + 3; d <= n; d += 3) dapAn = max(dapAn, p[b] - p[a] + p[d] - p[c]);

    cout << dapAn << endl;

    return 0;
}
