// Lời giải trâu: lật thật từng quân theo từng truy vấn, O(n * k).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<int> a(n), b(n);
    for (int i = 0; i < n; i++) cin >> a[i] >> b[i];

    while (k--) {
        int t;
        cin >> t;

        for (int i = 0; i < n; i++)
            if (a[i] <= t) swap(a[i], b[i]);
    }

    cout << accumulate(a.begin(), a.end(), 0LL) << endl;

    return 0;
}
