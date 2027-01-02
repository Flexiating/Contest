// Sai: dùng số 32 bit nên bị tràn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    unsigned tongTruoc = 0;

    for (int i = 1; i <= n; i++) {
        unsigned b;
        cin >> b;

        unsigned tong = b * i;
        cout << (int)(tong - tongTruoc) << ' ';
        tongTruoc = tong;
    }

    cout << endl;

    return 0;
}
