// Trâu: thử mọi trạm đứng trước, O(N^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, d;
    cin >> n >> d;
    vector<long long> a(n), f(n, 1);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        for (int j = 0; j < i; j++) if (a[i] - a[j] >= d) f[i] = max(f[i], f[j] + 1);
    }
    cout << *max_element(f.begin(), f.end()) << '\n';
    return 0;
}
