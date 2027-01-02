// Số may mắn - cách khác: đọc như một xâu và xem kí tự cuối.

#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    cout << (s.back() == '9') << '\n';
}
