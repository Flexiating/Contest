// Lời giải trâu: thay chữ cái bằng dấu cách, đọc từng nhóm và thử mọi ước.

#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;

    int dem = 0;
    for (char &c : s) {
        if (isdigit(c)) dem++;
        else c = ' ';
    }

    stringstream doc(s);
    string nhom;
    long long lonNhat = 0;

    while (doc >> nhom) {
        if (nhom[0] == '0') continue;

        long long x = stoll(nhom);
        bool nguyenTo = x >= 2;
        for (long long i = 2; i < x; i++) {
            if (x % i == 0) { nguyenTo = false; break; }
        }

        if (nguyenTo) lonNhat = max(lonNhat, x);
    }

    cout << dem << '\n' << lonNhat << endl;

    return 0;
}
