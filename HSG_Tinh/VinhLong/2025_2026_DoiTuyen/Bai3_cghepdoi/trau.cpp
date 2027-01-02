// Lời giải trâu: với mỗi tổng nhỏ nhất S, thử mọi cách ghép trên tập bit. N <= 20.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;

    vector<long long> a(n);
    for (long long &x : a) cin >> x;

    if (n > 20) return 1;

    set<long long> tong;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) tong.insert(a[i] + a[j]);
    }

    int totNhat = 0;

    for (long long S : tong) {
        // f[mat]: số cặp nhiều nhất khi chỉ dùng các học sinh trong mat.
        vector<int> f(1 << n, 0);

        for (int mat = 1; mat < (1 << n); mat++) {
            int i = __builtin_ctz(mat);
            f[mat] = f[mat ^ (1 << i)];

            for (int j = i + 1; j < n; j++) {
                long long t = a[i] + a[j];
                if ((mat >> j & 1) && S <= t && t <= S + k) {
                    f[mat] = max(f[mat], f[mat ^ (1 << i) ^ (1 << j)] + 1);
                }
            }
        }

        totNhat = max(totNhat, f.back());
    }

    cout << totNhat << endl;

    return 0;
}
