// Lời giải trâu: chèn từng chữ cái vào đầu xâu kết quả, O(|S|^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;

    int tong = 0;
    string ketQua;

    for (char c : s) {
        if (c >= '0' && c <= '9')
            tong += c - '0';
        else
            ketQua.insert(0, 1, c);
    }

    if (ketQua == "") ketQua = "-1";

    cout << tong << endl << ketQua << endl;

    return 0;
}
