// Trâu: thử mọi xâu con, O(26 * N^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n, k;
        string a;
        cin >> n >> k >> a;
        long long kq = 0;
        for (int i = 0; i < n; i++) {
            int d[26] = {};
            for (int j = i; j < n; j++) {
                d[a[j] - 'a']++;
                for (int c = 0; c < 26; c++) kq += d[c] && 2 * d[c] - (j - i + 1) == k;
            }
        }
        cout << kq << '\n';
    }
    return 0;
}
