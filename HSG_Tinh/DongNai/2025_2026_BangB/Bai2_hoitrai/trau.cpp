// Hội trại - cách khác: đổi chữ cái thành dấu cách rồi đọc từng số.

#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;

    for (char &c : s) if (!isdigit(c)) c = ' ';

    istringstream doc(s);
    int tong = 0, x;

    while (doc >> x) tong += x;

    cout << tong << '\n';
}
