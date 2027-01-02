// Sai: dùng kiểu int nên tràn số khi N lớn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    unsigned int tong = 0;
    for (int i = 1; i < n; i++) tong += i;

    cout << (int)tong << endl;

    return 0;
}
