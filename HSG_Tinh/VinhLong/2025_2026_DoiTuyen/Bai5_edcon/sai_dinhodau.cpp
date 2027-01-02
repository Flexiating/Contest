// SAI: cho phép đỉnh nằm ở đầu hoặc cuối dãy con.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<long long> a(n);
    for (long long &x : a) cin >> x;

    vector<long long> t(a), g(a);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) if (a[j] < a[i]) t[i] = max(t[i], t[j] + a[i]);
    }
    for (int i = n - 1; i >= 0; i--) {
        for (int j = i + 1; j < n; j++) if (a[j] < a[i]) g[i] = max(g[i], g[j] + a[i]);
    }

    long long kq = 0;
    for (int i = 0; i < n; i++) kq = max(kq, t[i] + g[i] - a[i]);

    cout << kq << endl;

    return 0;
}
