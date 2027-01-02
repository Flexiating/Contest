// Trâu: với mỗi câu hỏi, tính XOR của mọi đoạn con, O(n^2).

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
            for (int i = l; i <= r; i++) for (int j = i, x = 0; j <= r; j++) tong += x ^= a[j];
            cout << tong << '\n';
        }
    }
    return 0;
}
