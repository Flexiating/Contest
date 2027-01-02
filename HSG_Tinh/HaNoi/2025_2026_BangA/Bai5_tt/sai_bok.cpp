// SAI: chỉ thử đoạn dài đúng K, bỏ qua các bội khác của K.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    long long s;
    cin >> n >> k >> s;

    vector<long long> a(n + 1, 0), w(n + 1, 0);

    for (int i = 1; i <= n; i++) { cin >> a[i]; a[i] += a[i - 1]; }
    for (int i = 1; i <= n; i++) { cin >> w[i]; w[i] += w[i - 1]; }

    long long dapAn = LLONG_MIN;

    for (int j = k; j <= n; j++) {
        if (w[j] - w[j - k] <= s) dapAn = max(dapAn, a[j] - a[j - k]);
    }

    cout << (dapAn == LLONG_MIN ? 0 : dapAn) << '\n';
}
