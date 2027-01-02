// Sai: tính cả những chữ không có mặt trong xâu con.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, k;
        string a;
        cin >> n >> k >> a;
        long long kq = 0;
        for (char c = 'a'; c <= 'z'; c++) {
            vector<int> d(2 * n + 1);
            int s = n;
            d[s]++;
            for (char x : a) {
                s += x == c ? 1 : -1;
                if (s - k >= 0 && s - k <= 2 * n) kq += d[s - k];
                d[s]++;
            }
        }
        cout << kq << '\n';
    }
    return 0;
}
