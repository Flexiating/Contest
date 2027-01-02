// SAI: quên cộng số nằm ở cuối xâu.

#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    int t = 0, x = 0;
    for (char c : s) {
        if (isdigit(c)) x = x * 10 + c - '0';
        else t += x, x = 0;
    }
    cout << t << '\n';
}
