// Sai: đòi mọi phần tử của dãy con cùng chia hết cho một số nguyên tố.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    unordered_map<int, long long> t;
    long long kq = 0;
    while (n--) {
        int a;
        cin >> a;
        kq = max<long long>(kq, a);
        int x = a;
        for (int p = 2; p * p <= x; p++) if (x % p == 0) {
            kq = max(kq, t[p] += a);
            while (x % p == 0) x /= p;
        }
        if (x > 1) kq = max(kq, t[x] += a);
    }
    cout << kq << '\n';
    return 0;
}
