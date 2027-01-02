// Đảo xâu - duyệt từ cuối về đầu, O(|S|)

#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;

    int tong = 0;
    string ketQua;

    for (int i = (int)s.size() - 1; i >= 0; i--) {
        if (isdigit(s[i]))
            tong += s[i] - '0';
        else
            ketQua += s[i];
    }

    cout << tong << endl;
    cout << (ketQua.empty() ? "-1" : ketQua) << endl;

    return 0;
}
