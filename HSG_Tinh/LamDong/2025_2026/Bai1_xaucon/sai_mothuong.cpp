// Sai: chỉ đếm xâu con bắt đầu bằng nguyên âm và kết thúc bằng phụ âm.

#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;

    long long x = 0, tong = 0;

    for (char c : s) {
        if (string("aeiou").find(c) != string::npos) x++;
        else tong += x;
    }

    cout << tong << endl;

    return 0;
}
