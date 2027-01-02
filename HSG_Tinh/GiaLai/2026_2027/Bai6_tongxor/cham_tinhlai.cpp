// Chậm: với mỗi câu hỏi, đếm lại từng bit trên cả đoạn, O(n * m * 27).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    while (m--) {
        int t, l, r;
        cin >> t >> l >> r;
        if (t == 1) a[l] = r;
        else {
            long long tong = 0;
            for (int b = 0; b < 27; b++) {
                long long mot = 0, x = 0;
                for (int i = l; i <= r; i++) x ^= a[i] >> b & 1, mot += x;
                tong += mot * (r - l + 2 - mot) << b;
            }
            cout << tong << '\n';
        }
    }
    return 0;
}
