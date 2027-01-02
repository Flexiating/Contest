// Trâu: với mỗi chữ số đích, thử mọi tập vị trí được đổi, O(10 * 2^n * n).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    string s;
    cin >> n >> k >> s;
    if (n > 20) return 0;

    pair<int, string> kq = {INT_MAX, ""};
    for (int d = 0; d < 10; d++) {
        for (int m = 0; m < 1 << n; m++) {
            string x = s;
            int c = 0;
            for (int i = 0; i < n; i++) if (m >> i & 1) c += abs(x[i] - '0' - d), x[i] = '0' + d;
            if (count(x.begin(), x.end(), '0' + d) >= k) kq = min(kq, {c, x});
        }
    }
    cout << kq.first << '\n' << kq.second << '\n';
    return 0;
}
