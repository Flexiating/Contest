// Xâu đặc biệt - lời giải trâu O(N^2): thử mọi xâu con, dừng khi nguyên âm
// và phụ âm xen kẽ quá một lần.

#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    long long k;
    cin >> s >> k;

    auto nguyenAm = [](char c) { return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u'; };

    int n = s.size();
    long long dapAn = 0;

    for (int i = 0; i < n; i++) {
        long long x = 0, y = 0;
        int doi = 0;

        for (int j = i; j < n; j++) {
            if (j > i && nguyenAm(s[j]) != nguyenAm(s[j - 1])) doi++;
            if (doi > 1) break;

            if (nguyenAm(s[j])) x += s[j];
            else                y += s[j];

            dapAn += (x > 0 && y > 0 && 0 <= x - y && x - y <= k);
        }
    }

    cout << dapAn << '\n';

    return 0;
}
