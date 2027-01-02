// Hội trại - O(độ dài xâu)
//
// Duyệt từng kí tự, ghép các chữ số liền nhau thành một số. Gặp chữ cái thì
// số đang ghép kết thúc, cộng nó vào tổng.

#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;

    int tong = 0, so = 0;

    for (char c : s) {
        if (isdigit(c)) {
            so = so * 10 + (c - '0');
        } else {
            tong += so;
            so = 0;
        }
    }

    tong += so;   // số nằm ở cuối xâu

    cout << tong << '\n';

    return 0;
}
