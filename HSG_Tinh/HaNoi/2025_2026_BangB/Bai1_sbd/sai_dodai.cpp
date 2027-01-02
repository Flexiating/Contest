// SAI: không xét chuỗi dài hơn mẫu.

#include <bits/stdc++.h>
using namespace std;

int main() {
    string s, mau = "CC-NNN.NN";
    getline(cin, s);

    for (int i = 0; i < 9; i++) {
        char c = i < (int) s.size() ? s[i] : ' ';
        bool ok = mau[i] == 'C' ? isupper(c) : mau[i] == 'N' ? isdigit(c) : c == mau[i];

        if (!ok) {
            cout << i + 1 << '\n';
            return 0;
        }
    }

    cout << 0 << '\n';
}
