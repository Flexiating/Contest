// SAI: chỉ đọc một chữ số sau mỗi nguyên tố.

#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;

    long long tong = 0;

    for (size_t i = 0; i < s.size(); i++) {
        if (isdigit(s[i])) continue;

        int m = s[i] == 'C' ? 12 : s[i] == 'H' ? 1 : 16;
        tong += m * (i + 1 < s.size() && isdigit(s[i + 1]) ? s[i + 1] - '0' : 1);
    }

    cout << tong << '\n';
}
