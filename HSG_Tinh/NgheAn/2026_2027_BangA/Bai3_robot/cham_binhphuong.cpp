// Chậm: quy hoạch động thử mọi điểm chia trước đó, O(N^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    double x;
    cin >> n >> x;

    vector<double> s(n + 1, 0);
    vector<long long> f(n + 1, 0), t(n + 1, 0);

    for (int i = 1; i <= n; i++) {
        int w;
        cin >> w;
        t[i] = t[i - 1] + w;
        s[i] = t[i];

        __int128 totNhat = (__int128)t[i] * t[i];

        for (int j = 1; j < i; j++) {
            __int128 d = t[i] - t[j];
            totNhat = min(totNhat, f[j] + d * d);
        }

        f[i] = totNhat + (long long)x;
    }

    cout << f[n] << endl;

    return 0;
}
