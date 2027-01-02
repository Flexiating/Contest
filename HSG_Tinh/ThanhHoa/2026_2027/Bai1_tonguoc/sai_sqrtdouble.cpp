// Sai: dùng sqrt kiểu double mà không chỉnh lại, sai với số gần 10^18.

#include <bits/stdc++.h>
using namespace std;

long long dem(long long x) {
    return (long long)sqrt((double)x) + (long long)sqrt((double)(x / 2));
}

int main() {
    int q;
    cin >> q;

    while (q--) {
        long long l, r;
        cin >> l >> r;
        cout << dem(r) - dem(l - 1) << '\n';
    }

    return 0;
}
