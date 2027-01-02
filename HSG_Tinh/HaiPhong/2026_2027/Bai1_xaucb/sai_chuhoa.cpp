// Sai: quên chữ cái in hoa, coi chúng như chữ số.

#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;

    int tong = 0, dapAn = 0;
    map<int, int> lanDau = {{0, 0}};

    for (int i = 1; i <= (int)s.size(); i++) {
        tong += islower(s[i - 1]) ? 1 : -1;

        if (lanDau.count(tong))
            dapAn = max(dapAn, i - lanDau[tong]);
        else
            lanDau[tong] = i;
    }

    cout << dapAn << endl;

    return 0;
}
