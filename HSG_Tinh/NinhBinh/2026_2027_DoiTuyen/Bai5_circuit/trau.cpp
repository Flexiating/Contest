// Trâu: thử mọi thứ tự cuối cùng của các điểm trên trục, chỉ dùng cho n <= 7.
//
// Với một thứ tự không có giao cắt, các điểm giữ nguyên phải có thứ tự đúng như ban đầu. Mọi thứ tự đều đạt được vì các điểm được
// dời tới vị trí thực tùy ý.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    if (n > 7) return 0;
    vector<int> x(n + 1), h(n);
    for (int i = 1; i <= n; i++) cin >> x[i];
    iota(h.begin(), h.end(), 1);

    int kq = n;
    do {
        vector<int> y(n + 1);
        for (int i = 1; i <= n; i++) y[i] = h[i - 1];
        bool cat = false;
        for (int i = 0; i < n && !cat; i++) for (int j = 0; j < i; j++) {
            auto [a, b] = minmax(y[i], y[i + 1]);
            auto [c, d] = minmax(y[j], y[j + 1]);
            cat |= (a < c && c < b && b < d) || (c < a && a < d && d < b);
        }
        if (cat) continue;
        vector<int> lech(n + 1);
        for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) if ((x[i] < x[j]) != (y[i] < y[j])) lech[i] |= 1 << (j - 1);
        for (int s = 0; s < 1 << n; s++) {
            bool ok = true;
            for (int i = 1; i <= n; i++) if (s >> (i - 1) & 1) ok &= !(lech[i] & s);
            if (ok) kq = min(kq, n - __builtin_popcount(s));
        }
    } while (next_permutation(h.begin(), h.end()));
    cout << kq << '\n';
    return 0;
}
