// Sai: coi dấu * là một kí tự thường nên không bao giờ khớp.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    string t, s;
    cin >> n >> m >> t >> s;

    vector<int> x(256, 0), y(256, 0);
    for (unsigned char c : t) x[c]++;

    int dapAn = 0;

    for (int i = 0; i < m; i++) {
        y[(unsigned char)s[i]]++;
        if (i >= n) y[(unsigned char)s[i - n]]--;
        if (i >= n - 1 && x == y) dapAn++;
    }

    cout << dapAn << endl;

    return 0;
}
