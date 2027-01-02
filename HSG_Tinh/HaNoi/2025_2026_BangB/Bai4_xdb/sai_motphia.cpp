// SAI: chỉ đếm xâu con có nguyên âm đứng trước phụ âm.

#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    long long k;
    cin >> s >> k;

    auto nguyenAm = [](char c) { return string("aeiou").find(c) != string::npos; };

    int n = s.size();
    long long dapAn = 0;

    for (int i = 0; i < n; i++) {
        long long x = 0, y = 0;

        for (int j = i; j < n; j++) {
            if (nguyenAm(s[j])) {
                if (y > 0) break;
                x += s[j];
            } else {
                y += s[j];
            }

            dapAn += (x > 0 && y > 0 && 0 <= x - y && x - y <= k);
        }
    }

    cout << dapAn << '\n';
}
