// Đèn lồng - lời giải trâu O(N^2): thử mọi đoạn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;

    int n = s.size();
    int dapAn = 0;

    for (int i = 0; i < n; i++) {
        int vang = 0, doDen = 0;

        for (int j = i; j < n; j++) {
            if (s[j] == 'V') vang++;
            else             doDen++;

            if (vang == 2 * doDen) dapAn = max(dapAn, j - i + 1);
        }
    }

    cout << dapAn << '\n';

    return 0;
}
