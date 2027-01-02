// Sai: nhân hai số 32 bit nên bị tràn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;

    unsigned x = 0;
    for (char c : s) x += string("aeiou").find(c) != string::npos;

    cout << (int)(x * ((unsigned)s.size() - x)) << endl;

    return 0;
}
