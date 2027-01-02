// Lời giải trâu: với mỗi đoạn, đếm lại từng màu từ đầu, O(n^3).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n, dapAn = 0;
        cin >> n;

        vector<int> a(n);
        for (int &x : a) cin >> x;

        for (int l = 0; l < n; l++) {
            for (int r = l; r < n; r += 2) {
                int dem[31] = {0}, le = 0;

                for (int i = l; i <= r; i++) dem[a[i]]++;
                for (int mau = 1; mau <= 30; mau++) le += dem[mau] % 2;

                if (le == 1) dapAn = max(dapAn, (r - l) / 2);
            }
        }

        cout << dapAn << '\n';
    }

    return 0;
}
