// Trâu: thử mọi xâu con, O(n^2)

#include <bits/stdc++.h>
using namespace std;

bool nguyenAm(char c) {
    return string("aeiou").find(c) != string::npos;
}

int main() {
    string s;
    cin >> s;

    int n = s.size();
    long long dapAn = 0;

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (nguyenAm(s[i]) != nguyenAm(s[j])) dapAn++;
        }
    }

    cout << dapAn << endl;

    return 0;
}
