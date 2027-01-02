// Sai: bỏ chữ số nhưng quên đảo ngược xâu.

#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;

    int tong = 0;
    string ketQua;

    for (char c : s) {
        if (isdigit(c))
            tong += c - '0';
        else
            ketQua += c;
    }

    cout << tong << endl;
    cout << (ketQua.empty() ? "-1" : ketQua) << endl;

    return 0;
}
