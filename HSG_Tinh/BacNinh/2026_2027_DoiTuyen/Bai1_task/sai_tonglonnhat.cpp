// Sai: coi chi phí của nhóm là giá trị lớn nhất của a_i + b_i.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= n; i++) {
        long long b;
        cin >> b;
        a[i] += b;
    }

    vector<long long> f(n + 1, 1e18), g;
    f[0] = 0;
    while (k--) {
        g.assign(n + 1, 1e18);
        vector<array<long long, 3>> st;
        for (int j = 1; j <= n; j++) {
            long long m = f[j - 1];
            while (!st.empty() && st.back()[0] <= a[j]) m = min(m, st.back()[1]), st.pop_back();
            long long tot = m + a[j];
            if (!st.empty()) tot = min(tot, st.back()[2]);
            st.push_back({a[j], m, tot});
            g[j] = tot;
        }
        f = g;
    }

    cout << f[n] << '\n';
    return 0;
}
