// Sai: dùng sqrt kiểu double mà không chỉnh lại, sai với số gần 10^18.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    int q;
    cin >> n >> q;

    while (q--) {
        long long l, r;
        cin >> l >> r;

        long long lon = sqrt((double)r), dem = lon - (long long)sqrt((double)(l - 1));

        if (dem == 0)
            cout << "0 0\n";
        else
            cout << dem << ' ' << lon * lon << '\n';
    }

    return 0;
}
