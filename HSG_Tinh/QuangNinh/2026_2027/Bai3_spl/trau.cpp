// Trâu: quy hoạch động f[i] = số đoạn ít nhất của i số đầu, kiểm tra tích từng cặp, O(n^2) tới O(n^3).

#include <bits/stdc++.h>
using namespace std;

bool chinhPhuong(long long x) {
    long long r = sqrtl(x);
    while (r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;
    return r * r == x;
}

int main() {
    int n;
    cin >> n;

    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    vector<int> f(n + 1, 1e9);
    f[0] = 0;

    for (int i = 1; i <= n; i++) {
        for (int j = i; j >= 1; j--) {
            bool trung = false;
            for (int k = j + 1; k <= i; k++) trung |= chinhPhuong(a[j] * a[k]);
            if (trung) break;
            f[i] = min(f[i], f[j - 1] + 1);
        }
    }

    cout << f[n] << '\n';
    return 0;
}
